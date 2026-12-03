// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GAS_KT : ModuleRules
{
	public GAS_KT(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"GameplayTags",
			"GameplayAbilities",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"GAS_KT",
			"GAS_KT/Variant_Horror",
			"GAS_KT/Variant_Horror/UI",
			"GAS_KT/Variant_Shooter",
			"GAS_KT/Variant_Shooter/AI",
			"GAS_KT/Variant_Shooter/UI",
			"GAS_KT/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
