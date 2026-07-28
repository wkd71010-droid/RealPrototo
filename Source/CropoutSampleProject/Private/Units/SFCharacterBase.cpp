// Copyright StrikeForge Project. All Rights Reserved.

#include "Units/SFCharacterBase.h"
#include "Components/WidgetComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

ASFCharacterBase::ASFCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	// 1 프로토 유닛 = 150cm 기준. 일반 유닛 신장 약 180cm
	GetCapsuleComponent()->InitCapsuleSize(45.f, 90.f);

	StatusWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("StatusWidget"));
	StatusWidget->SetupAttachment(RootComponent);
	StatusWidget->SetWidgetSpace(EWidgetSpace::Screen);
	StatusWidget->SetRelativeLocation(FVector(0.f, 0.f, 130.f));

	// 일꾼끼리 충돌하지 않는다 (GDD §20-8) — 파생 클래스에서 조정
	GetCharacterMovement()->bUseRVOAvoidance = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationYaw = false;
}

void ASFCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	CurrentHP = MaxHP;
	Tags.Add(OwnerSide == ESFSide::Player ? TEXT("Side.Player") : TEXT("Side.Enemy"));
}

void ASFCharacterBase::ApplyCombatDamage_Implementation(float RawDamage, float Penetration, AActor* DamageCauser)
{
	if (bDead)
	{
		return;
	}

	// 관통은 대상의 피해 감소를 상쇄한다 (GDD §13.3)
	const float EffectiveArmor = FMath::Max(0.f, GetEffectiveArmor() - Penetration);
	const float Final = RawDamage * (1.f - EffectiveArmor);

	CurrentHP = FMath::Max(0.f, CurrentHP - Final);

	if (CurrentHP <= 0.f)
	{
		HandleDeath(DamageCauser);
	}
}

ESFTargetClass ASFCharacterBase::GetTargetClass_Implementation() const
{
	return ESFTargetClass::CombatUnit;
}

float ASFCharacterBase::GetHealthPercent_Implementation() const
{
	return MaxHP > 0.f ? CurrentHP / MaxHP : 0.f;
}

FSFSelectionInfo ASFCharacterBase::GetSelectionInfo_Implementation() const
{
	FSFSelectionInfo Info;
	Info.HealthPercent = GetHealthPercent_Implementation();
	Info.bOwnedByPlayer = (OwnerSide == ESFSide::Player);
	return Info;
}

void ASFCharacterBase::HandleDeath(AActor* DamageCauser)
{
	bDead = true;
	OnUnitDied();
	// TODO: 사망 처리(연출 후 Destroy)는 파생 클래스에서 확장
}
