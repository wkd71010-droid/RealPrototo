// Copyright StrikeForge Project. All Rights Reserved.

#include "Core/SFGameMode.h"
#include "Core/SFGameState.h"
#include "Core/SFPlayerController.h"
#include "Core/SFCameraPawn.h"
#include "Data/SFStageData.h"
#include "Engine/DataTable.h"

ASFGameMode::ASFGameMode()
{
	GameStateClass = ASFGameState::StaticClass();
	PlayerControllerClass = ASFPlayerController::StaticClass();
	DefaultPawnClass = ASFCameraPawn::StaticClass();

	bStartPlayersAsSpectators = false;
}

void ASFGameMode::BeginPlay()
{
	Super::BeginPlay();
	ApplyStageData();
}

void ASFGameMode::ApplyStageData()
{
	ASFGameState* SFGameState = GetGameState<ASFGameState>();
	if (!SFGameState || !StageData)
	{
		return;
	}

	SFGameState->PlayerMineral = StageData->StartMineral;
	SFGameState->PlayerAether = StageData->StartAether;
	SFGameState->EnemyMineral = StageData->EnemyStartMineral;
	SFGameState->WaveTimeRemaining = StageData->WaveInterval;

	if (!StageData->bAllowFactionChoice)
	{
		PlayerFaction = StageData->PlayerFaction;
	}

	// TODO(프로그래머 C): 시작 일꾼 스폰, 슬롯 개방 적용, 자원 지대 배율 적용
}

bool ASFGameMode::GetUnitRow(FName UnitID, FSFUnitRow& OutRow) const
{
	if (!UnitTable || UnitID.IsNone())
	{
		return false;
	}

	if (const FSFUnitRow* Row = UnitTable->FindRow<FSFUnitRow>(UnitID, TEXT("GetUnitRow"), false))
	{
		OutRow = *Row;
		return true;
	}
	return false;
}

bool ASFGameMode::GetBuildingRow(FName BuildingID, FSFBuildingRow& OutRow) const
{
	if (!BuildingTable || BuildingID.IsNone())
	{
		return false;
	}

	if (const FSFBuildingRow* Row = BuildingTable->FindRow<FSFBuildingRow>(BuildingID, TEXT("GetBuildingRow"), false))
	{
		OutRow = *Row;
		return true;
	}
	return false;
}
