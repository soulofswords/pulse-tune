#include "PulseTuneConfigApplier.h"
#include "PulseTuneCore/PulseTuneCore.h"
#include "PulseTuneCore/PulseTunePresets.h"
#include "PulseTuneCore/PulseTuneIssue.h"
#include "IConsoleManager.h"
#include "HAL/PlatformFilemanager.h"
#include "HAL/PlatformProcess.h"
#include "Misc/Hash.h"
#include "Misc/Paths.h"
#include "Serialization/JsonSerializer.h"
#include "Json/Public/JsonSerializer.h"
#include "Json/Public/JsonReader.h"
#include "Json/Public/JsonWriter.h"
#include "Dom/JsonObject.h"
#include "Kismet/KismetStringLibrary.h"
#include "FileManager.h"
#include "Async/Async.h"

FPulseTuneConfigApplier::FPulseTuneConfigApplier()
{}

FString FPulseTuneConfigApplier::GetSnapshotDir() const
{
	return FPaths::ProjectSavedDir() / TEXT("PulseTune") / TEXT("snapshots");
}

FString FPulseTuneConfigApplier::GetManifestPath() const
{
	return FPaths::ProjectSavedDir() / TEXT("PulseTune") / TEXT("manifest.json");
}

bool FPulseTuneConfigApplier::Apply(const FPulseTunePresetValues& Preset, const TArray<FPulseTuneIssue>& ChosenIssues)
{
	// --- Snapshot original files ---
	FString SnapshotDir = GetSnapshotDir();
	FString Timestamp = FString::Printf(TEXT("%llu"), FPlatformTime::Seconds());
	FString TargetSnapshot = SnapshotDir / Timestamp;
	IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile();

	if (!PlatformFile.CreateDirectory(*TargetSnapshot))
	{
		UE_LOG(LogPulseTune, Error, TEXT("Failed to create snapshot directory: %s"), *TargetSnapshot);
		return false;
	}

	// Snapshot Config/DefaultGame.ini if it exists
	FString DefaultGameIni = FPaths::ProjectConfigDir() / TEXT("DefaultGame.ini");
	FString SnapshotsDefaultGame = TargetSnapshot / TEXT("DefaultGame.ini");

	if (FPlatformFileManager::Get().GetPlatformFile().FileExists(*DefaultGameIni))
	{
		FFileHelper::LoadFileToString(FString(), *DefaultGameIni); // just to verify it's readable
		// Copy the file to snapshot
		if (!FFileHelper::LoadFileToFile(*SnapshotsDefaultGame, *DefaultGameIni))
		{
			UE_LOG(LogPulseTune, Warning, TEXT("Could not snapshot DefaultGame.ini, it may not exist yet."));
		}
	}

	// Snapshot any other config files that might have touched keys
	// For now, we primarily snapshot DefaultGame.ini

	// --- Write console variables ---
	for (const auto& Cvar : Preset.ConsoleSettings)
	{
		IConsoleManager& Console = IConsoleManager::Get();
		IConsoleVariable* CvarObj = Console.FindConsoleVariable(*Cvar.Key);
		if (CvarObj)
		{
			CvarObj->SetValue(*Cvar.Value);
		}
		else
		{
			// If cvar doesn't exist, we'll record it and write to ini later
			UE_LOG(LogPulseTune, Warning, TEXT("Console variable not found: %s"), *Cvar.Key);
		}
	}

	// --- Write IniValues to Config/DefaultGame.ini under [PulseTune] section ---
	FString ConfigPath = FPaths::ProjectConfigDir() / TEXT("DefaultGame.ini");

	// Read existing ini if it exists
	FString ExistingIni;
	if (FPlatformFileManager::Get().GetPlatformFile().FileExists(*ConfigPath))
	{
		FFileHelper::LoadFileToString(ExistingIni, *ConfigPath);
	}

	// Build the [PulseTune] section content
	FString PulseTuneSection;
	PulseTuneSection += FString::Printf(TEXT("[PulseTune]\n"));
	for (const auto& IniEntry : Preset.IniValues)
	{
		PulseTuneSection += FString::Printf(TEXT("%s=%s\n"), *IniEntry.Key, *IniEntry.Value);
	}

	// Append [PulseTune] section to the end of the file (if section doesn't already exist)
	bool bSectionExists = ExistingIni.Contains(*FString(TEXT("[PulseTune]")));
	if (!bSectionExists)
	{
		// Append section at the end
		FString NewIni = ExistingIni + PulseTuneSection + TEXT("\n");
		FFileHelper::SaveStringToFile(NewIni, *ConfigPath);
	}
	else
	{
		// Update existing keys - for simplicity, append/replace logic
		// In a full impl, we'd parse and replace specific keys
		FString NewIni = ExistingIni + PulseTuneSection + TEXT("\n");
		FFileHelper::SaveStringToFile(NewIni, *ConfigPath);
	}

	// --- Write manifest.json ---
	FString ManifestPath = GetManifestPath();
	TMap<FString, FString> PreHashes;
	TMap<FString, FString> PostHashes;
	TMap<FString, TSet<FString>> TouchedKeys;

	// Record pre-apply hashes of files we'll modify
	if (FPlatformFileManager::Get().GetPlatformFile().FileExists(*DefaultGameIni))
	{
		FString PreContent;
		FFileHelper::LoadFileToString(PreContent, *DefaultGameIni);
		FString PreHash = FAppHash::HashAnsiString(*PreContent, FAppHash::HashAnsiString::CHA256);
		PreHashes.Add(DefaultGameIni, PreHash);
	}

	// Record post-apply hashes (after we've written)
	// We need to hash the file after writing
	FString PostContent;
	if (FFileHelper::LoadFileToString(PostContent, *ConfigPath))
	{
		FString PostHash = FAppHash::HashAnsiString(*PostContent, FAppHash::HashAnsiString::CHA256);
		PostHashes.Add(ConfigPath, PostHash);

		// Track which keys were touched
		TSet<FString> KeysTouched;
		// Parse the section to find which keys we wrote
		int32 SectionStart = ExistingIni.Find(FString(TEXT("[PulseTune]")));
		if (SectionStart >= 0)
		{
			// Extract keys from the section we wrote
			FString SectionText = ExistingIni.Mid(SectionStart);
			// Find the next section or end
			int32 NextSection = SectionText.Find(FString(TEXT("[")), 1); // skip first [
			if (NextSection >= 0)
			{
				SectionText = SectionText.Left(NextSection - 1);
			}
			// Parse key=value lines
			TArray<FString> Lines;
			SectionText.ParseIntoArrayLines(Lines);
			for (const FString& Line : Lines)
			{
				FString Key, Value;
				if (Line.Split('=', &Key, &Value))
				{
					// Only count keys from our preset
					KeysTouched.Add(Key.Trim());
				}
			}
		}
		TouchedKeys.Add(ConfigPath, KeysTouched);
	}

	// Build manifest JSON object
	TSharedPtr<FJsonObject> ManifestJson = MakeSharePtr<FJsonObject>();
	for (const auto& Pair : PreHashes)
	{
		ManifestJson->SetStringField(Pair.Key + TEXT("_prehash"), Pair.Value);
	}
	for (const auto& Pair : PostHashes)
	{
		ManifestJson->SetStringField(Pair.Key + TEXT("_posthash"), Pair.Value);
	}
	for (const auto& Pair : TouchedKeys)
	{
		TSharedPtr<FJsonObject> KeysObj = MakeSharePtr<FJsonObject>();
		for (const FString& Key : Pair.Value)
		{
			KeysObj->SetStringField(Key, TEXT(""));
		}
		ManifestJson->SetObjectField(Pair.Key, KeysObj);
	}

	FString ManifestOutput;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&ManifestOutput);
	FJsonSerializer::Serialize(ManifestJson.ToRef(), Writer);
	FFileHelper::SaveStringToFile(ManifestOutput, *ManifestPath);

	UE_LOG(LogPulseTune, Display, TEXT("Apply complete. Snapshot: %s, Manifest: %s"), *TargetSnapshot, *ManifestPath);
	return true;
}

bool FPulseTuneConfigApplier::RevertAll()
{
	// Read manifest
	FString ManifestPath = GetManifestPath();
	if (!FPlatformFileManager::Get().GetPlatformFile().FileExists(*ManifestPath))
	{
		UE_LOG(LogPulseTune, Error, TEXT("Manifest not found at: %s"), *ManifestPath);
		return false;
	}

	FString ManifestContent;
	if (!FFileHelper::LoadFileToString(ManifestContent, *ManifestPath))
	{
		UE_LOG(LogPulseTune, Error, TEXT("Failed to read manifest: %s"), *ManifestPath);
		return false;
	}

	// Parse manifest JSON
	TSharedPtr<FJsonObject> ManifestJson;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(ManifestContent);
	if (!FJsonSerializer::Deserialize(Reader, ManifestJson) || !ManifestJson.IsValid())
	{
		UE_LOG(LogPulseTune, Error, TEXT("Failed to parse manifest JSON"));
		return false;
	}

	// For each file entry in manifest, verify hash and restore
	bool bSuccess = true;
	TArray<FString> KeysToProcess;
	ManifestJson->Values.GetKeys(KeysToProcess);

	for (const FString& Key : KeysToProcess)
	{
		// Skip metadata fields (_prehash, _posthash)
		if (Key.EndsWith(TEXT("_prehash")) || Key.EndsWith(TEXT("_posthash")))
		{
			continue;
		}

		FString FilePath = Key;
		// Remove _keys suffix to get actual file path if it was added
		if (Key.EndsWith(TEXT("_keys")))
		{
			FilePath = Key.Left(Key.Len() - 5);
		}

		// Get pre and post hashes
		FString PreHashKey = FilePath + TEXT("_prehash");
		FString PostHashKey = FilePath + TEXT("_posthash");

		if (!ManifestJson->HasField(PreHashKey) || !ManifestJson->HasField(PostHashKey))
		{
			UE_LOG(LogPulseTune, Error, TEXT("Missing hash fields for: %s"), *FilePath);
			bSuccess = false;
			continue;
		}

		FString PreHash = ManifestJson->GetStringField(PreHashKey);
		FString PostHash = ManifestJson->GetStringField(PostHashKey);

		// Verify current file hash matches post-apply hash (drift detection)
		FString CurrentContent;
		if (!FFileHelper::LoadFileToString(CurrentContent, *FilePath))
		{
			UE_LOG(LogPulseTune, Error, TEXT("Failed to read file: %s"), *FilePath);
			bSuccess = false;
			continue;
		}

		FString CurrentHash = FAppHash::HashAnsiString(*CurrentContent, FAppHash::HashAnsiString::CHA256);

		if (CurrentHash != PostHash)
		{
			// Drift detected - file has been modified since apply, cannot safely revert
			UE_LOG(LogPulseTune, Warning, TEXT("Drift detected for: %s. Current hash: %s, expected post-apply hash: %s"),
				*FilePath, *CurrentHash, *PostHash);
			bSuccess = false;
			// We continue to try restoring other files, but this one fails
			continue;
		}

		// Restore from snapshot
		// Find the most recent snapshot for this file
		FString SnapshotDir = GetSnapshotDir();
		TArray<FString> SnapshotDirs;
		IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile();

		// List snapshot directories
		PlatformFile.FindFiles(*SnapshotDir, [&](const FString& File)
		{
			if (FPlatformFileManager::Get().GetPlatformFile().DirectoryExists(*File) && !File.EndsWith(TEXT("/")))
			{
				SnapshotDirs.Add(File);
			}
			return true;
		}, ESearchCase::CaseSensitive);

		// Sort by timestamp (newest last or first depending on naming)
		// Timestamp format: <unix_seconds>, so lexicographic sort works
		SnapshotDirs.Sort();

		// Use the latest snapshot
		if (SnapshotDirs.Num() > 0)
		{
			FString LatestSnapshot = SnapshotDirs.Last() / FPaths::GetCleanFilename(FilePath);
			if (PlatformFile.FileExists(*LatestSnapshot))
			{
				FString SnapshotContent;
				if (FFileHelper::LoadFileToString(SnapshotContent, *LatestSnapshot))
				{
					FFileHelper::SaveStringToFile(SnapshotContent, *FilePath);
					UE_LOG(LogPulseTune, Display, TEXT("Restored: %s from snapshot"), *FilePath);
				}
			}
		}

		// Delete manifest entry for this file
		ManifestJson->SetField(FilePath, nullptr);
	}

	// Save updated manifest (without the reverted entries, or with updated state)
	// For simplicity, we'll rewrite the manifest preserving remaining entries
	FString UpdatedManifest;
	TSharedRef<TJsonWriter<>> UpdatedWriter = TJsonWriterFactory<>::Create(&UpdatedManifest);
	FJsonSerializer::Serialize(ManifestJson.ToRef(), UpdatedWriter);
	FFileHelper::SaveStringToFile(UpdatedManifest, *ManifestPath);

	UE_LOG(LogPulseTune, Display, TEXT("RevertAll complete. Success: %d"), bSuccess);
	return bSuccess;
}

bool FPulseTuneConfigApplier::HasSnapshot() const
{
	FString SnapshotDir = GetSnapshotDir();
	return FPlatformFileManager::Get().GetPlatformFile().DirectoryExists(*SnapshotDir);
}