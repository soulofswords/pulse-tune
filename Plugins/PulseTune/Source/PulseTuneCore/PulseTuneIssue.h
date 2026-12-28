#pragma once

#include "CoreMinimal.h"

// Enum types defined as plain C++ enums (UE5.9 compatible)
typedef uint8 EPulseTuneLayer;
static const EPulseTuneLayer PulseTuneLayer_Settings = 0;
static const EPulseTuneLayer PulseTuneLayer_Asset = 1;
static const EPulseTuneLayer PulseTuneLayer_Logic = 2;

typedef uint8 EPulseTuneSeverity;
static const EPulseTuneSeverity PulseTuneSeverity_Low = 0;
static const EPulseTuneSeverity PulseTuneSeverity_Medium = 1;
static const EPulseTuneSeverity PulseTuneSeverity_High = 2;
static const EPulseTuneSeverity PulseTuneSeverity_Critical = 3;

typedef uint8 EPulseTuneRisk;
static const EPulseTuneRisk PulseTuneRisk_Safe = 0;
static const EPulseTuneRisk PulseTuneRisk_Visual = 1;
static const EPulseTuneRisk PulseTuneRisk_LogicImpact = 2;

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