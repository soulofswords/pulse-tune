#pragma once

#include "CoreMinimal.h"
#include "Containers/Map.h"
#include "Containers/Set.h"
#include "Modules/ModuleManager.h"

DECLARE_LOG_CATEGORY_EXTERN(LogPulseTune, Log, All);

UENUM(BlueprintType)
enum class EPulseTuneLayer : uint8
{
	Settings UMETA(DisplayName = "Settings"),
	Asset UMETA(DisplayName = "Asset"),
	Logic UMETA(DisplayName = "Logic")
};

UENUM(BlueprintType)
enum class EPulseTuneSeverity : uint8
{
	Low UMETA(DisplayName = "Low"),
	Medium UMETA(DisplayName = "Medium"),
	High UMETA(DisplayName = "High"),
	Critical UMETA(DisplayName = "Critical")
};

UENUM(BlueprintType)
enum class EPulseTuneRisk : uint8
{
	Safe UMETA(DisplayName = "Safe"),
	Visual UMETA(DisplayName = "Visual"),
	LogicImpact UMETA(DisplayName = "LogicImpact")
};

/** Represents a single optimization issue/snapshot captured during a scan. */
struct FPulseTuneIssue
{
	FString Id;

	EPulseTuneLayer Layer;

	EPulseTuneSeverity Severity;

	EPulseTuneRisk Risk;

	bool bAutoFixable;

	FString Title;

	FString Detail;

	double EstimatedImpactMs;

	/** Before FPS value */
	float BeforeFps;

	/** After FPS value */
	float AfterFps;

	/** Before GPU time (ms) */
	float BeforeGpuTimeMs;

	/** After GPU time (ms) */
	float AfterGpuTimeMs;

	/** Timestamp when the issue was captured */
	FString Timestamp;

	/** Whether the issue has been resolved/applied */
	bool bResolved;

	FPulseTuneIssue()
		: BeforeFps(0.0f)
		, AfterFps(0.0f)
		, BeforeGpuTimeMs(0.0f)
		, AfterGpuTimeMs(0.0f)
		, bResolved(false)
	{}
};

/** Preset configuration for one-click optimization. */
struct FPulseTunePreset
{
	FString PresetName;

	FString Description;

	TMap<FString, FString> Settings;

	bool bIsDefault;

	FPulseTunePreset()
		: bIsDefault(false)
	{}
};

/** Report of a scan session, containing issues and metadata. */
struct FPulseTuneReport
{
	FString ProjectPath;

	double ScanTimeMs;

	TArray<FPulseTuneIssue> Issues;

	FPulseTuneReport()
		: ScanTimeMs(0.0)
	{}
};

/** Values for one of the three target presets (Low/Mid/High). */
struct FPulseTunePresetValues
{
	FString Name;

	TMap<FString, FString> ConsoleSettings;

	TMap<FString, FString> IniValues;

	FPulseTunePresetValues()
	{}
};

/** Returns the three presets (Low, Mid, High) with console/ini settings. */
TArray<FPulseTunePresetValues> PulseTuneGetPresets();

/** Convert a report to JSON string. */
bool PulseTuneReportToJson(const FPulseTuneReport& Report, FString& OutJson);

/** Parse JSON string into a report. */
bool PulseTuneJsonToReport(const FString& Json, FPulseTuneReport& OutReport);

/** Core module interface. */
class FPulseTuneCoreModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};