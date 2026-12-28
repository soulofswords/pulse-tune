#pragma once

#include "CoreMinimal.h"
#include "PulseTunePresets.h"
#include "PulseTuneIssue.h"

class FPulseTuneConfigApplier
{
public:
	FPulseTuneConfigApplier();

	bool Apply(const FPulseTunePresetValues& Preset, const TArray<FPulseTuneIssue>& ChosenIssues);
	bool RevertAll();
	bool HasSnapshot() const;

private:
	FString GetSnapshotDir() const;
	FString GetManifestPath() const;
};
