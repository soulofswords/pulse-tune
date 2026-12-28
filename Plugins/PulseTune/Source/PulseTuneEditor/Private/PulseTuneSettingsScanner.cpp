#include "PulseTuneSettingsScanner.h"
#include "HAL/IConsoleManager.h"
#include "Misc/ConfigCacheIni.h"

TArray<FPulseTuneIssue> FPulseTuneSettingsScanner::Scan(const FPulseTunePresetValues& TargetPreset)
{
	TArray<FPulseTuneIssue> Issues;

	// Scan Console Variables
	for (const auto& Kvp : TargetPreset.ConsoleSettings)
	{
		const FString& Key = Kvp.Key;
		const FString& TargetValueStr = Kvp.Value;

		IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(*Key);
		if (CVar)
		{
			FString CurrentValueStr = CVar->GetString();
			
			// Assuming higher numerical value is "heavier" for settings
			float CurrentValue = FCString::Atof(*CurrentValueStr);
			float TargetValue = FCString::Atof(*TargetValueStr);

			if (CurrentValue > TargetValue)
			{
				FPulseTuneIssue Issue;
				Issue.Id = TEXT("Settings.") + Key;
				Issue.Layer = EPulseTuneLayer::Settings;
				Issue.bAutoFixable = true;
				Issue.Risk = EPulseTuneRisk::Safe;
				Issue.Title = FString::Printf(TEXT("Setting %s is too heavy"), *Key);
				Issue.Detail = FString::Printf(TEXT("Current: %s, Target: %s"), *CurrentValueStr, *TargetValueStr);
				
				GetSeverityAndImpact(Key, Issue.Severity, Issue.EstimatedImpactMs);
				
				Issues.Add(Issue);
			}
		}
	}

	// Scan Ini Values
	for (const auto& Kvp : TargetPreset.IniValues)
	{
		const FString& Key = Kvp.Key;
		const FString& TargetValueStr = Kvp.Value;
		
		FString CurrentValueStr;
		// Assume engine ini for now as per plan
		if (GConfig->GetString(TEXT("/Script/Engine.Engine"), *Key, CurrentValueStr, GEngineIni))
		{
			float CurrentValue = FCString::Atof(*CurrentValueStr);
			float TargetValue = FCString::Atof(*TargetValueStr);
			
			if (CurrentValue > TargetValue)
			{
				FPulseTuneIssue Issue;
				Issue.Id = TEXT("Settings.") + Key;
				Issue.Layer = EPulseTuneLayer::Settings;
				Issue.bAutoFixable = true;
				Issue.Risk = EPulseTuneRisk::Safe;
				Issue.Title = FString::Printf(TEXT("Ini Setting %s is too heavy"), *Key);
				Issue.Detail = FString::Printf(TEXT("Current: %s, Target: %s"), *CurrentValueStr, *TargetValueStr);
				
				GetSeverityAndImpact(Key, Issue.Severity, Issue.EstimatedImpactMs);
				
				Issues.Add(Issue);
			}
		}
	}

	return Issues;
}

void FPulseTuneSettingsScanner::GetSeverityAndImpact(const FString& Key, EPulseTuneSeverity& OutSeverity, double& OutImpactMs)
{
	// Static table
	if (Key.Contains(TEXT("Shadow")))
	{
		OutSeverity = EPulseTuneSeverity::High;
		OutImpactMs = 2.5;
	}
	else if (Key.Contains(TEXT("Shader")))
	{
		OutSeverity = EPulseTuneSeverity::Medium;
		OutImpactMs = 1.5;
	}
	else
	{
		OutSeverity = EPulseTuneSeverity::Low;
		OutImpactMs = 0.5;
	}
}
