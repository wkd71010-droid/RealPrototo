// Copyright StrikeForge Project. All Rights Reserved.

#include "Core/SFGameState.h"

ASFGameState::ASFGameState()
{
	PrimaryActorTick.bCanEverTick = true;
}

bool ASFGameState::CanAfford(int32 Mineral, int32 Aether) const
{
	return PlayerMineral >= Mineral && PlayerAether >= Aether;
}

bool ASFGameState::SpendResource(int32 Mineral, int32 Aether)
{
	// TODO(프로그래머 C): 실패 사유를 UI 로 통지하는 경로 추가
	if (!CanAfford(Mineral, Aether))
	{
		return false;
	}

	PlayerMineral -= Mineral;
	PlayerAether -= Aether;
	OnResourceChanged.Broadcast(PlayerMineral, PlayerAether);
	return true;
}

void ASFGameState::AddResource(int32 Mineral, int32 Aether, ESFSide Side)
{
	if (Side == ESFSide::Player)
	{
		PlayerMineral += Mineral;
		PlayerAether += Aether;
		OnResourceChanged.Broadcast(PlayerMineral, PlayerAether);
	}
	else if (Side == ESFSide::Enemy)
	{
		EnemyMineral += Mineral;
		EnemyAether += Aether;
	}
}
