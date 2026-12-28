#pragma once

#include "CoreMinimal.h"
#include "PulseTuneIssue.h"
#include "PulseTunePresets.h"

class PULSETUNEEDITOR_API FPulseTuneSettingsScanner
{
public:
	static TArray<FPulseTuneIssue> Scan(const FPulseTunePresetValues& TargetPreset);

private:
	static void GetSeverityAndImpact(const FString& Key, EPulseTuneSeverity& OutSeverity, double& OutImpactMs);
};
