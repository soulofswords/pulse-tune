// Copyright (c) 2026 soulofswords. All rights reserved.

using UnrealBuildTool;

public class PulseTuneDemoEditorTarget : TargetRules
{
	public PulseTuneDemoEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		ExtraModuleNames.AddRange(new string[] { "PulseTuneDemo" });
	}
}
