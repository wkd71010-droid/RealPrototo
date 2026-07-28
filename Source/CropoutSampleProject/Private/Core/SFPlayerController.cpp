// Copyright StrikeForge Project. All Rights Reserved.

#include "Core/SFPlayerController.h"
#include "EnhancedInputSubsystems.h"

ASFPlayerController::ASFPlayerController()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;
	DefaultMouseCursor = EMouseCursor::Default;
}

void ASFPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (ULocalPlayer* LP = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void ASFPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// TODO(프로그래머 C): UEnhancedInputComponent 로 캐스팅 후 액션 바인딩
	// Ex) EIC->BindAction(IA_Select, ETriggerEvent::Started, this, &ASFPlayerController::HandleSelect);
}

void ASFPlayerController::SetPendingBuilding(FName BuildingID)
{
	PendingBuildingID = BuildingID;
}

void ASFPlayerController::CancelPendingBuilding()
{
	PendingBuildingID = NAME_None;
}

void ASFPlayerController::HandleSelect()
{
	// TODO: 커서 하단 액터 트레이스 → BPI_SF_Selectable 이면 선택,
	//       PendingBuildingID 가 유효하고 슬롯이면 지휘관에게 건설 명령
}

void ASFPlayerController::HandleCommand()
{
	// TODO: 자원 지대면 가장 가까운 일꾼 파견 (GDD §7.3)
	//       지면이면 지휘관 이동 명령
}

void ASFPlayerController::HandleSkill(ESFCommanderSkill Skill)
{
	// TODO: 티어 확인 → 쿨다운 확인 → 지휘관 위치 기준 범위 효과 적용
}

void ASFPlayerController::HandleCancel()
{
	CancelPendingBuilding();
}
