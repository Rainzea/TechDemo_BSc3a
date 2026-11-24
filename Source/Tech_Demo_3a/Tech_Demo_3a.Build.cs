// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Tech_Demo_3a : ModuleRules
{
	public Tech_Demo_3a(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"GameplayTasks",
			"NavigationSystem",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"Niagara",
			"UMG",
			"Slate",
			"NavigationSystem"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Tech_Demo_3a",
			"Tech_Demo_3a/Variant_Strategy",
			"Tech_Demo_3a/Variant_Strategy/UI",
			"Tech_Demo_3a/Variant_TwinStick",
			"Tech_Demo_3a/Variant_TwinStick/AI",
			"Tech_Demo_3a/Variant_TwinStick/Gameplay",
			"Tech_Demo_3a/Variant_TwinStick/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
