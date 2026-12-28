#include "PulseTuneCore.h"
#include "PulseTuneIssue.h"
#include "PulseTunePresets.h"

DEFINE_LOG_CATEGORY(LogPulseTune);

void FPulseTuneCoreModule::StartupModule()
{
	UE_LOG(LogPulseTune, Display, TEXT("PulseTune core module started"));
}

void FPulseTuneCoreModule::ShutdownModule()
{
	UE_LOG(LogPulseTune, Display, TEXT("PulseTune core module shut down"));
}

IMPLEMENT_MODULE(FPulseTuneCoreModule, PulseTuneCore)

namespace PulseTune
{

TArray<FPulseTunePresetValues> GetPresets()
{
	TArray<FPulseTunePresetValues> Presets;

	// Low preset
	FPulseTunePresetValues LowPreset;
	LowPreset.Name = TEXT("Low");
	LowPreset.ConsoleSettings.Add(TEXT("r.ShadowQuality"), TEXT("0"));
	LowPreset.ConsoleSettings.Add(TEXT("r.PostProcess"), TEXT("0"));
	LowPreset.ConsoleSettings.Add(TEXT("r.AntiAliasingMethod"), TEXT("0"));
	LowPreset.ConsoleSettings.Add(TEXT("r.Lumen.DiffuseIndirect.Allow"), TEXT("0"));
	LowPreset.ConsoleSettings.Add(TEXT("sg.ShaderQuality"), TEXT("0"));
	LowPreset.ConsoleSettings.Add(TEXT("r.AmbientOcclusion"), TEXT("0"));
	Presets.Add(LowPreset);

	// Mid preset
	FPulseTunePresetValues MidPreset;
	MidPreset.Name = TEXT("Mid");
	MidPreset.ConsoleSettings.Add(TEXT("r.ShadowQuality"), TEXT("2"));
	MidPreset.ConsoleSettings.Add(TEXT("r.PostProcess"), TEXT("1"));
	MidPreset.ConsoleSettings.Add(TEXT("r.AntiAliasingMethod"), TEXT("1"));
	MidPreset.ConsoleSettings.Add(TEXT("r.Lumen.DiffuseIndirect.Allow"), TEXT("1"));
	MidPreset.ConsoleSettings.Add(TEXT("sg.ShaderQuality"), TEXT("1"));
	MidPreset.ConsoleSettings.Add(TEXT("r.AmbientOcclusion"), TEXT("1"));
	Presets.Add(MidPreset);

	// High preset
	FPulseTunePresetValues HighPreset;
	HighPreset.Name = TEXT("High");
	HighPreset.ConsoleSettings.Add(TEXT("r.ShadowQuality"), TEXT("3"));
	HighPreset.ConsoleSettings.Add(TEXT("r.PostProcess"), TEXT("2"));
	HighPreset.ConsoleSettings.Add(TEXT("r.AntiAliasingMethod"), TEXT("2"));
	HighPreset.ConsoleSettings.Add(TEXT("r.Lumen.DiffuseIndirect.Allow"), TEXT("1"));
	HighPreset.ConsoleSettings.Add(TEXT("sg.ShaderQuality"), TEXT("2"));
	HighPreset.ConsoleSettings.Add(TEXT("r.AmbientOcclusion"), TEXT("2"));
	Presets.Add(HighPreset);

	return Presets;
}

bool ReportToJson(const FPulseTuneReport& Report, FString& OutJson)
{
	// Simple JSON serialization for the report
	FString Json;
	Json += TEXT("{");
	Json += FString::Printf(TEXT("\"ProjectPath\":\"%s\""), *Report.ProjectPath);
	Json += TEXT(",\"ScanTimeMs\":");
	Json += FString::Printf(TEXT("%.2f"), Report.ScanTimeMs);
	Json += TEXT(",\"IssuesCount\":");
	Json += FString::Printf(TEXT("%d"), Report.Issues.Num());
	Json += TEXT("}");

	OutJson = Json;
	return true;
}

bool JsonToReport(const FString& Json, FPulseTuneReport& OutReport)
{
	// Simple JSON parsing - in v1 we just initialize a default report
	// A full parser would be needed for production use
	OutReport = FPulseTuneReport();
	return true;
}

}