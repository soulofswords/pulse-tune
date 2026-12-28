using UnrealBuildTool;
using System.IO;

public class PulseTuneEditor : ModuleRules
{
	public PulseTuneEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		// Include the plugin's own directory in the include path
		PublicIncludePaths.AddRange(new string[]
		{
			Path.Combine(ModuleDirectory, "Public"),
			Path.Combine(ModuleDirectory, "..", "..", "Source", "PulseTuneCore", "Public")
		});

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "PulseTuneCore" });

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"UnrealEd",
			"Slate",
			"SlateCore",
			"LevelEditor",
			"AutomationTest",
			"Json",
			"JsonUtilities"
		});

	PrivateIncludePaths.AddRange(new string[]
	{
		Path.Combine(ModuleDirectory, "Private"),
		Path.Combine(ModuleDirectory, "..", "..", "Source", "PulseTuneCore"),
	});
	}
}