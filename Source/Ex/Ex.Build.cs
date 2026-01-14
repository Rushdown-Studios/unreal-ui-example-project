// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class Ex : ModuleRules
{
	public Ex(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange([
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore"
		]);

		PrivateDependencyModuleNames.AddRange([
			"Slate",
			"SlateCore",
			"UMG",
			"EnhancedInput",
			"ModelViewViewModel",
		]);
	}
}
