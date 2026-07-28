// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class CropoutSampleProject : ModuleRules
{
	public CropoutSampleProject(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		// STRIKE FORGE 추가 의존 모듈
		//   EnhancedInput  : SFPlayerController 의 입력 매핑
		//   AIModule       : 유닛/일꾼 이동 (AIController, MoveTo)
		//   NavigationSystem : NavMesh 경로 탐색
		//   UMG            : 체력 바 등 WidgetComponent
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"NavigationSystem",
			"UMG"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");
	}
}
