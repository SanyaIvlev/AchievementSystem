// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class AchievementSystem : ModuleRules
{
	public AchievementSystem(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate",
			"DeveloperSettings",
			"EditorSubsystem"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {
			"UnrealEd" });

		PublicIncludePaths.AddRange(new string[] {
			"AchievementSystem",
			"AchievementSystem/Variant_Platforming",
			"AchievementSystem/Variant_Platforming/Animation",
			"AchievementSystem/Variant_Combat",
			"AchievementSystem/Variant_Combat/AI",
			"AchievementSystem/Variant_Combat/Animation",
			"AchievementSystem/Variant_Combat/Gameplay",
			"AchievementSystem/Variant_Combat/Interfaces",
			"AchievementSystem/Variant_Combat/UI",
			"AchievementSystem/Variant_SideScrolling",
			"AchievementSystem/Variant_SideScrolling/AI",
			"AchievementSystem/Variant_SideScrolling/Gameplay",
			"AchievementSystem/Variant_SideScrolling/Interfaces",
			"AchievementSystem/Variant_SideScrolling/UI",
			System.IO.Path.Combine(ModuleDirectory, "../AchievementSystem"),
			System.IO.Path.Combine(ModuleDirectory, "../AchievementSystem/SubSystemWork"),
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
