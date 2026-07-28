// Copyright StrikeForge Project. All Rights Reserved.

#include "Actors/SFCoreBuilding.h"

ASFCoreBuilding::ASFCoreBuilding()
{
	MaxHP = 2400.f;

	DropOffPoint = CreateDefaultSubobject<USceneComponent>(TEXT("DropOffPoint"));
	DropOffPoint->SetupAttachment(Root);
	DropOffPoint->ComponentTags.Add(TEXT("DropOff"));
	DropOffPoint->SetRelativeLocation(FVector(500.f, 0.f, 0.f));

	SpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("SpawnPoint"));
	SpawnPoint->SetupAttachment(Root);
	SpawnPoint->ComponentTags.Add(TEXT("UnitSpawn"));
	SpawnPoint->SetRelativeLocation(FVector(700.f, 0.f, 0.f));
}

bool ASFCoreBuilding::EnqueueWorker()
{
	// TODO(프로그래머 B): 자원 차감 및 상한(15기) 확인은 호출부에서 수행
	if (WorkerQueueCount == 0)
	{
		WorkerBuildTimeRemaining = SFRules::WorkerBuildTime;
	}
	WorkerQueueCount++;
	return true;
}

void ASFCoreBuilding::RequestCommanderRespawn(int32 CurrentTier)
{
	switch (CurrentTier)
	{
	case 3:  CommanderRespawnRemaining = SFRules::CommanderRespawnT3; break;
	case 2:  CommanderRespawnRemaining = SFRules::CommanderRespawnT2; break;
	default: CommanderRespawnRemaining = SFRules::CommanderRespawnT1; break;
	}
	// TODO(프로그래머 C): 타이머 종료 시 CommanderClass 스폰
}

FVector ASFCoreBuilding::GetDropOffLocation() const
{
	return DropOffPoint ? DropOffPoint->GetComponentLocation() : GetActorLocation();
}

FVector ASFCoreBuilding::GetSpawnLocation() const
{
	return SpawnPoint ? SpawnPoint->GetComponentLocation() : GetActorLocation();
}

void ASFCoreBuilding::HandleDestroyed(AActor* DamageCauser)
{
	Super::HandleDestroyed(DamageCauser);
	// TODO(프로그래머 C): 스테이지 종료 판정 — 아군이면 패배, 적이면 승리
}
