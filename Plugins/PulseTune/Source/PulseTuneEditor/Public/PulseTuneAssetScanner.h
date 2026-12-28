#pragma once

#include "CoreMinimal.h"
#include "PulseTuneCore.h"
#include "PulseTuneIssue.h"
#include "PulseTunePresets.h"

class FPulseTuneAssetScanner
{
public:
	/**
	 * Scans the entire project for asset-related optimization issues.
	 * @param ProjectPath The project path to scan (can be empty to use current project path)
	 * @return FPulseTuneReport containing all Asset-layer issues found
	 */
	static FPulseTuneReport ScanAll(const FString& ProjectPath = TEXT(""));
};