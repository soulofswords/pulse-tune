// Copyright (c) 2026 soulofswords. All rights reserved.

using UnrealBuildTool;

public class PulseTuneDemo : ModuleRules
{
	public PulseTuneDemo(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
	}
}