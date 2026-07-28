// Copyright StrikeForge Project. All Rights Reserved.

#include "Actors/SFBuildingBase.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"

ASFBuildingBase::ASFBuildingBase()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	BuildingMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuildingMesh"));
	BuildingMesh->SetupAttachment(Root);
	BuildingMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BuildingMesh->SetCollisionResponseToAllChannels(ECR_Block);

	StatusWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("StatusWidget"));
	StatusWidget->SetupAttachment(Root);
	StatusWidget->SetWidgetSpace(EWidgetSpace::Screen);
	StatusWidget->SetRelativeLocation(FVector(0.f, 0.f, 600.f));
}

void ASFBuildingBase::BeginPlay()
{
	Super::BeginPlay();

	CurrentHP = MaxHP;
	Tags.Add(OwnerSide == ESFSide::Player ? TEXT("Side.Player") : TEXT("Side.Enemy"));
	Tags.Add(TEXT("Type.Building"));
}

void ASFBuildingBase::ApplyCombatDamage_Implementation(float RawDamage, float Penetration, AActor* DamageCauser)
{
	if (bDestroyed)
	{
		return;
	}

	// 건물은 피해 감소를 갖지 않는다. 관통은 유닛 대상에만 의미가 있다.
	CurrentHP = FMath::Max(0.f, CurrentHP - RawDamage);

	if (CurrentHP <= 0.f)
	{
		HandleDestroyed(DamageCauser);
	}
}

ESFTargetClass ASFBuildingBase::GetTargetClass_Implementation() const
{
	return ESFTargetClass::ProductionBuilding;
}

float ASFBuildingBase::GetHealthPercent_Implementation() const
{
	return MaxHP > 0.f ? CurrentHP / MaxHP : 0.f;
}

void ASFBuildingBase::OnSelected_Implementation()
{
	// TODO(UI): 선택 하이라이트
}

void ASFBuildingBase::OnDeselected_Implementation()
{
	// TODO(UI): 하이라이트 해제
}

FSFSelectionInfo ASFBuildingBase::GetSelectionInfo_Implementation() const
{
	FSFSelectionInfo Info;
	Info.HealthPercent = GetHealthPercent_Implementation();
	Info.bOwnedByPlayer = (OwnerSide == ESFSide::Player);
	return Info;
}

void ASFBuildingBase::RepairBy(float HealAmount)
{
	if (bDestroyed)
	{
		return;
	}
	CurrentHP = FMath::Min(MaxHP, CurrentHP + HealAmount);
}

void ASFBuildingBase::HandleDestroyed(AActor* DamageCauser)
{
	bDestroyed = true;
	OnBuildingDestroyed();

	// TODO(프로그래머 C): 슬롯을 잔해 상태로 전환(5초), 파괴 보상 광물 50 지급
}
