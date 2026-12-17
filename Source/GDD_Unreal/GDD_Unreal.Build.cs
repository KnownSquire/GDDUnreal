// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GDD_Unreal : ModuleRules
{
	public GDD_Unreal(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"GDD_Unreal",
			"GDD_Unreal/Variant_Platforming",
			"GDD_Unreal/Variant_Platforming/Animation",
			"GDD_Unreal/Variant_Combat",
			"GDD_Unreal/Variant_Combat/AI",
			"GDD_Unreal/Variant_Combat/Animation",
			"GDD_Unreal/Variant_Combat/Gameplay",
			"GDD_Unreal/Variant_Combat/Interfaces",
			"GDD_Unreal/Variant_Combat/UI",
			"GDD_Unreal/Variant_SideScrolling",
			"GDD_Unreal/Variant_SideScrolling/AI",
			"GDD_Unreal/Variant_SideScrolling/Gameplay",
			"GDD_Unreal/Variant_SideScrolling/Interfaces",
			"GDD_Unreal/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
