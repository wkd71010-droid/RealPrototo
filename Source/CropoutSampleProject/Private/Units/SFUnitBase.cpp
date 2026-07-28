// Copyright StrikeForge Project. All Rights Reserved.

#include "Units/SFUnitBase.h"
#include "GameFramework/CharacterMovementComponent.h"

ASFUnitBase::ASFUnitBase()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASFUnitBase::InitializeFromRow(const FSFUnitRow& Row)
{
	MaxHP = Row.MaxHP;
	CurrentHP = Row.MaxHP;
	Armor = Row.Armor;
	Attack = Row.Attack;
	AttackRange = Row.AttackRange;
	AttackCooldown = Row.AttackCooldown;
	Penetration = Row.Penetration;
	SplashRadius = Row.SplashRadius;
	UnitRole = Row.Role;

	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->MaxWalkSpeed = Row.MoveSpeed;
	}
}

bool ASFUnitBase::PrefersWorkerOverBuilding() const
{
	// 돌격 · 암살 · 광역은 경제 견제 역할을 갖는다
	return UnitRole == ESFUnitRole::Charge
		|| UnitRole == ESFUnitRole::Assassin
		|| UnitRole == ESFUnitRole::Splash;
}

AActor* ASFUnitBase::FindBestTarget()
{
	// TODO(프로그래머 A):
	//  1) 교전 반경 내 적 전투 유닛
	//  2) 교전 반경 내 적 지휘관
	//  3) PrefersWorkerOverBuilding() 에 따라 일꾼 / 생산 건물 순서 결정
	//  4) 없으면 적 핵심 건물 방향으로 전진
	// 판정은 반드시 ISFDamageable 인터페이스로 수행할 것 (캐스팅 금지)
	return nullptr;
}

void ASFUnitBase::PerformAttack(AActor* Target)
{
	// TODO(프로그래머 A): 인터페이스 호출로 피해 적용, SplashRadius 처리
}

void ASFUnitBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (AttackCooldownRemaining > 0.f)
	{
		AttackCooldownRemaining -= DeltaSeconds;
	}

	// TODO(프로그래머 A): 타겟 재탐색 주기, 이동, 교전 상태 머신
}
