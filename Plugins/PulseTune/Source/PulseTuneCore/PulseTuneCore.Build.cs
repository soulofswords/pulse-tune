using UnrealBuildTool;
using System.IO;

public class PulseTuneCore : ModuleRules
{
	public PulseTuneCore(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicIncludePaths.Add(ModuleDirectory);

		// Core must stay editor-free: it compiles into shipping game targets too.
		// If a module here ever starts containing "Editor" in its name, the
		// PulseTune.Editor.CoreIsEditorFree automation test must fail.
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
	}
}
