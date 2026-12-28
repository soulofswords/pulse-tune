// Copyright (c) 2026 soulofswords. All rights reserved.

using UnrealBuildTool;

public class PulseTuneDemoTarget : TargetRules
{
	public PulseTuneDemoTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		ExtraModuleNames.AddRange(new string[] { "PulseTuneDemo" });
	}
}