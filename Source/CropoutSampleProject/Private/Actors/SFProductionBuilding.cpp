// Copyright StrikeForge Project. All Rights Reserved.

#include "Actors/SFProductionBuilding.h"

ASFProductionBuilding::ASFProductionBuilding()
{
	UnitSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("UnitSpawnPoint"));
	UnitSpawnPoint->SetupAttachment(Root);
	UnitSpawnPoint->ComponentTags.Add(TEXT("UnitSpawn"));
	UnitSpawnPoint->SetRelativeLocation(FVector(250.f, 0.f, 0.f));
}

void ASFProductionBuilding::StartConstruction(float BuildTime)
{
	ConstructionTimeRemaining = FMath::Max(0.f, BuildTime);
	OnConstructionProgress(0.f);
}

void ASFProductionBuilding::ToggleProduction()
{
	bProductionPaused = !bProductionPaused;
}

bool ASFProductionBuilding::ApplyUpgrade()
{
	if (UpgradeLevel > 0)
	{
		return false;
	}

	UpgradeLevel = 1;

	// TODO(프로그래머 C): DT_Buildings 의 UpgradeType 에 따라 효과 적용
	//   Charge   → ProduceCount + 1
	//   Assassin → 생산 유닛 이동 속도 +25%
	//   Siege    → 생산 유닛 공격력 증가
	//   Defense  → 생산 유닛 체력·방어력 증가
	//   Splash   → 생산 유닛 광역 범위 증가
	return true;
}

void ASFProductionBuilding::AccelerateProduction(float Ratio)
{
	ProductionTimeRemaining *= FMath::Clamp(1.f - Ratio, 0.f, 1.f);
}

FVector ASFProductionBuilding::GetUnitSpawnLocation() const
{
	return UnitSpawnPoint ? UnitSpawnPoint->GetComponentLocation() : GetActorLocation();
}
