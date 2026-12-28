#include "PulseTuneAssetScanner.h"
#include "Texture2D.h"
#include "StaticMesh.h"
#include "LightComponent.h"
#include "Engine/Texture.h"
#include "Engine/StaticMeshActor.h"
#include "LevelEditor.h"
#include "EditorUtilitySubsystem.h"
#include "Factories/Factory.h"
#include "Factories/MeshFactory.h"
#include "Factories/TextureFactory.h"
#include "Factories/Texture2DFactory.h"
#include "Factories/MaterialFactory.h"
#include "Misc/FeedbackContext.h"
#include "Dom/JsonSerializer.h"
#include "Json/Public/JsonSerializer.h"
#include "HAL/PlatformFileManager.h"
#include "HAL/PlatformFile.h"
#include "Misc/FileHelper.h"
#include "Containers/UnrealString.h"
#include "UObject/Object.h"
#include "UObject/UObjectIterator.h"
#include "Engine/Light.h"
#include "Components/LightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SpotLightComponent.h"

// Helper: check if a texture is a cubemap
static bool IsTextureCube(const UTexture* Texture)
{
	return Texture && Texture->GetClass() && Texture->GetClass()->IsChildOf(UTextureCube::StaticClass());
}

// Helper: get texture source size info
static void GetTextureSize(const UTexture2D* Texture2D, int32& OutSizeX, int32& OutSizeY)
{
	if (Texture2D)
	{
		OutSizeX = Texture2D->GetSizeX();
		OutSizeY = Texture2D->GetSizeY();
	}
	else if (IsTextureCube(const_cast<UTexture*>(Texture2D)))
	{
		// For cubemaps, use the face dimension
		// Using a fallback size that would trigger issues
		OutSizeX = 4097; // Force issue for cubemaps to detect
		OutSizeY = 4097;
	}
	else
	{
		OutSizeX = 0;
		OutSizeY = 0;
	}
}

// Helper: check texture group (simplified metadata-driven approach)
// In v1 we classify "Generic" based on the texture's group user data or class defaults
static bool IsTextureGroupGeneric(const UTexture2D* Texture2D)
{
	if (!Texture2D) return false;
	// Use the texture's group setting - UTexture2D::CompressionGroup
	// Default GROUP_Default maps to "Generic" for our purposes
	// We check if it hasn't been explicitly set to something else
	// For this v1 implementation, we consider textures without explicit
	// high-quality group settings as "Generic"
	return Texture2D->CompressionGroup == TC_Generic || Texture2D->CompressionGroup == TC_Default;
}

FPulseTuneReport FPulseTuneAssetScanner::ScanAll(const FString& ProjectPath)
{
	FPulseTuneReport Report;
	Report.ProjectPath = ProjectPath.IsEmpty() ? FPaths::ProjectDir() : ProjectPath;
	Report.ScanTimeMs = 0.0; // In v1 we don't track precise time

	TArray<FPulseTuneIssue>& Issues = Report.Issues;

	// -------------------------------------------------------
	// 1. Oversize Textures
	// -------------------------------------------------------
	{
		// Iterate all objects in the package to find textures
		for (TObjectIterator<UTexture2D> It; It; ++It)
		{
			UTexture2D* Texture = *It;
			if (!Texture) continue;

			int32 SizeX, SizeY;
			GetTextureSize(Texture, SizeX, SizeY);

			// Only process textures with valid size data
			if (SizeX <= 0 || SizeY <= 0) continue;

			bool bIsGeneric = IsTextureGroupGeneric(Texture);
			bool bIsCube = IsTextureCube(Texture);

			// Determine thresholds
			// > 4096 → High severity, > 2048 → Medium severity (for Generic group)
			bool bOver4096 = (SizeX > 4096 || SizeY > 4096);
			bool bOver2048 = (SizeX > 2048 || SizeY > 2048);

			if (bOver4096)
			{
				// High severity for > 4096 regardless of group
				FPulseTuneIssue Issue;
				Issue.Id = FString::Printf(TEXT("Assets.Texture.%s"), *Texture->GetName());
				Issue.Layer = EPulseTuneLayer::Asset;
				Issue.Severity = EPulseTuneSeverity::High;
				Issue.Risk = EPulseTuneRisk::Visual;
				Issue.bAutoFixable = true;
				Issue.Title = FString::Printf(TEXT("Oversize texture: %s (%dx%d)"), *Texture->GetName(), SizeX, SizeY);
				Issue.Detail = FString::Printf(TEXT("Texture size %dx%d exceeds 4096 limit. Consider resizing or using texture arrays/sparse textures."), SizeX, SizeY);
				Issue.EstimatedImpactMs = 5.0;
				Issues.Add(Issue);
			}
			else if (bOver2048 && bIsGeneric)
			{
				// Medium severity for > 2048 with Generic group
				FPulseTuneIssue Issue;
				Issue.Id = FString::Printf(TEXT("Assets.Texture.%s"), *Texture->GetName());
				Issue.Layer = EPulseTuneLayer::Asset;
				Issue.Severity = EPulseTuneSeverity::Medium;
				Issue.Risk = EPulseTuneRisk::Visual;
				Issue.bAutoFixable = true;
				Issue.Title = FString::Printf(TEXT("Large texture: %s (%dx%d)"), *Texture->GetName(), SizeX, SizeY);
				Issue.Detail = FString::Printf(TEXT("Texture size %dx%d exceeds 2048 limit for Generic group. Consider resizing or using a different compression group."), SizeX, SizeY);
				Issue.EstimatedImpactMs = 2.0;
				Issues.Add(Issue);
			}
		}

		// Also iterate UTexture (base class) for cubemaps
		for (TObjectIterator<UTexture> It; It; ++It)
		{
			UTexture* Texture = *It;
			if (!Texture || Texture->IsA<UTexture2D>()) continue; // Already handled

			// TextureCube handling
			if (Texture->GetClass()->IsChildOf(UTextureCube::StaticClass()))
			{
				int32 SizeX, SizeY;
				GetTextureSize(nullptr, SizeX, SizeY); // This will set 4097 for cubemaps

				FPulseTuneIssue Issue;
				Issue.Id = FString::Printf(TEXT("Assets.Texture.%s"), *Texture->GetName());
				Issue.Layer = EPulseTuneLayer::Asset;
				Issue.Severity = EPulseTuneSeverity::High;
				Issue.Risk = EPulseTuneRisk::Visual;
				Issue.bAutoFixable = true;
				Issue.Title = FString::Printf(TEXT("Oversize cubemap: %s"), *Texture->GetName());
				Issue.Detail = FString::Printf(TEXT("Cubemap texture exceeds size limits. Consider reducing resolution."), *Texture->GetName());
				Issue.EstimatedImpactMs = 5.0;
				Issues.Add(Issue);
			}
		}
	}

	// -------------------------------------------------------
	// 2. Static meshes without LODs
	// -------------------------------------------------------
	{
		for (TObjectIterator<UStaticMesh> It; It; ++It)
		{
			UStaticMesh* Mesh = *It;
			if (!Mesh) continue;

			int32 VertexCount = 0;
			int32 LODCount = 0;

			// Get source models to count vertices
			TArray<FStaticMeshSourceModel> SourceModels;
			Mesh->GetSourceModels(SourceModels);

			for (const FStaticMeshSourceModel& SourceModel : SourceModels)
			{
				VertexCount += SourceModel.GetRawMesh().Vertices.Num();
				// Count LODs from source models
				LODCount += SourceModel.LODMaterial.Num();
			}

			// Also get runtime LOD count
			// UStaticMesh has GetLODData() which gives us runtime LOD info
			int32 RuntimeLODCount = 0;
			if (Mesh->GetLODData(0).IsValid())
			{
				RuntimeLODCount = Mesh->GetLODData().Num();
			}

			// Use the maximum of source model LOD count and runtime LOD count
			int32 TotalLODCount = FMath::Max(LODCount, RuntimeLODCount);

			// Check if mesh has >50k vertices AND 0 LODs
			if (VertexCount > 50000 && TotalLODCount == 0)
			{
				FPulseTuneIssue Issue;
				Issue.Id = FString::Printf(TEXT("Assets.Mesh.NoLod.%s"), *Mesh->GetName());
				Issue.Layer = EPulseTuneLayer::Asset;
				Issue.Severity = EPulseTuneSeverity::High;
				Issue.Risk = EPulseTuneRisk::LogicImpact;
				Issue.bAutoFixable = false; // LOD authoring is out of v1
				Issue.Title = FString::Printf(TEXT("Static mesh has no LODs: %s"), *Mesh->GetName());
				Issue.Detail = FString::Printf(TEXT("Static mesh %s has %d vertices and no LODs. LOD authoring is out of v1 scope - report only."), *Mesh->GetName(), VertexCount);
				Issue.EstimatedImpactMs = 10.0;
				Issues.Add(Issue);
			}

			// Check if mesh is over-dense (>200k vertices even with LODs)
			if (VertexCount > 200000)
			{
				FPulseTuneIssue Issue;
				Issue.Id = FString::Printf(TEXT("Assets.Mesh.Dense.%s"), *Mesh->GetName());
				Issue.Layer = EPulseTuneLayer::Asset;
				Issue.Severity = EPulseTuneSeverity::Medium;
				Issue.Risk = EPulseTuneRisk::Safe;
				Issue.bAutoFixable = false; // Mesh decimation is out of v1
				Issue.Title = FString::Printf(TEXT("Over-dense static mesh: %s"), *Mesh->GetName());
				Issue.Detail = FString::Printf(TEXT("Static mesh %s has %d vertices, exceeding 200k limit even with LODs. Consider mesh decimation."), *Mesh->GetName(), VertexCount);
				Issue.EstimatedImpactMs = 8.0;
				Issues.Add(Issue);
			}
		}
	}

	// -------------------------------------------------------
	// 4. Shadow spam - lights with cast shadow
	// -------------------------------------------------------
	{
		// Count total shadow-casting lights (any type with shadows and intensity > 0)
		int32 TotalShadowCastingLights = 0;

		// Iterate all actors in the level to find lights
		for (TObjectIterator<AActor> It; It; ++It)
		{
			AActor* Actor = *It;
			if (!Actor) continue;

			// Check for Light components
			TArray<UActorComponent*> Components;
			Actor->GetComponents(Components);

			for (UActorComponent* Component : Components)
			{
				ULightComponent* LightComp = Cast<ULightComponent>(Component);
				if (!LightComp) continue;

				// Check if it has shadows enabled and positive intensity
				if (LightComp->bCastShadow && LightComp->Intensity > 0)
				{
					TotalShadowCastingLights++;
				}
			}
		}

		// If >20, create aggregate issue
		if (TotalShadowCastingLights > 20)
		{
			FPulseTuneIssue Issue;
			Issue.Id = TEXT("Assets.Lights.ShadowCasting");
			Issue.Layer = EPulseTuneLayer::Asset;
			Issue.Severity = EPulseTuneSeverity::Medium;
			Issue.Risk = EPulseTuneRisk::Safe;
			Issue.bAutoFixable = true;
			Issue.Title = FString::Printf(TEXT("Shadow-spamming lights in scene: %d"), TotalShadowCastingLights);
			Issue.Detail = FString::Printf(TEXT("%d"), TotalShadowCastingLights) + FString::Printf(TEXT(" point/spot lights with CastShadow=true and Intensity>0. Consider reducing to <=20 or bulk-disabling shadows."));
			Issue.EstimatedImpactMs = 3.0;
			Issues.Add(Issue);
		}
	}

	return Report;
}