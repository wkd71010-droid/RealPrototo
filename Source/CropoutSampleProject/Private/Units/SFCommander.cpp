// Copyright StrikeForge Project. All Rights Reserved.

#include "Units/SFCommander.h"
#include "Actors/SFBuildSlot.h"
#include "GameFramework/CharacterMovementComponent.h"

ASFCommander::ASFCommander()
{
	PrimaryActorTick.bCanEverTick = true;

	MaxHP = 600.f;
	Armor = 0.25f;

	BannerPoint = CreateDefaultSubobject<USceneComponent>(TEXT("BannerPoint"));
	BannerPoint->SetupAttachment(RootComponent);
	BannerPoint->ComponentTags.Add(TEXT("Banner"));
	BannerPoint->SetRelativeLocation(FVector(-60.f, 0.f, 120.f));

	// 지휘관 이동 속도 750cm/s (프로토 5.0 × 150)
	GetCharacterMovement()->MaxWalkSpeed = 750.f;
}

void ASFCommander::BeginPlay()
{
	Super::BeginPlay();

	// 스킬 3종 기본값. Tier 1 은 시작부터 사용 가능 (GDD §20-30)
	if (Skills.Num() < 3)
	{
		Skills.SetNum(3);

		Skills[0].Duration = 12.f; Skills[0].Cooldown = 30.f; Skills[0].Radius = 1650.f; // 채굴 지원
		Skills[1].Duration = 12.f; Skills[1].Cooldown = 36.f; Skills[1].Radius = 1650.f; // 생산 지원
		Skills[2].Duration = 12.f; Skills[2].Cooldown = 42.f; Skills[2].Radius = 1650.f; // 전투 지원
	}
}

void ASFCommander::IssueMoveOrder(const FVector& WorldLocation)
{
	HoldLocation = WorldLocation;
	bHasHoldLocation = true;

	// TODO(프로그래머 C): AIController 또는 직접 이동으로 HoldLocation 까지 이동.
	//   도착 후 자동 복귀하지 않고 그 자리에 머문다.
}

void ASFCommander::EnqueueBuildOrder(FName BuildingID, ASFBuildSlot* Slot)
{
	if (!Slot || !Slot->IsBuildable())
	{
		return;
	}

	FSFBuildOrder Order;
	Order.BuildingID = BuildingID;
	Order.TargetSlot = Slot;
	BuildOrders.Add(Order);

	Slot->SetSlotState(ESFSlotState::Reserved);
	PlayCommandGesture();
}

void ASFCommander::CancelAllBuildOrders()
{
	for (const FSFBuildOrder& Order : BuildOrders)
	{
		if (Order.TargetSlot)
		{
			Order.TargetSlot->SetSlotState(ESFSlotState::Available);
		}
	}
	BuildOrders.Empty();
}

bool ASFCommander::TryUseSkill(ESFCommanderSkill Skill)
{
	const int32 Index = static_cast<int32>(Skill);
	if (!Skills.IsValidIndex(Index) || bDead)
	{
		return false;
	}

	FSFSkillState& State = Skills[Index];
	if (State.CooldownRemaining > 0.f)
	{
		return false;
	}

	// TODO(프로그래머 C): 티어 확인, 범위 내 대상 수집 및 즉발 효과 적용
	//   채굴 지원   → 범위 내 일꾼의 채굴을 즉시 완료 + 지속 버프
	//   생산 지원   → 범위 내 건물의 생산 대기를 60% 단축 + 지속 버프
	//   전투 지원   → 범위 내 아군 유닛 공·방 증가
	//   대상이 0 이면 쿨다운을 소모하지 않고 false 를 반환할 것

	State.ActiveRemaining = State.Duration;
	State.CooldownRemaining = State.Cooldown;

	OnSkillActivated(Skill, State.Radius, 0);
	return true;
}

bool ASFCommander::IsSkillActive(ESFCommanderSkill Skill) const
{
	const int32 Index = static_cast<int32>(Skill);
	return Skills.IsValidIndex(Index) && Skills[Index].ActiveRemaining > 0.f;
}

float ASFCommander::GetSkillRadius(ESFCommanderSkill Skill) const
{
	const int32 Index = static_cast<int32>(Skill);
	return Skills.IsValidIndex(Index) ? Skills[Index].Radius : 0.f;
}

void ASFCommander::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	for (FSFSkillState& State : Skills)
	{
		if (State.ActiveRemaining > 0.f)  { State.ActiveRemaining  -= DeltaSeconds; }
		if (State.CooldownRemaining > 0.f){ State.CooldownRemaining -= DeltaSeconds; }
	}

	// TODO(프로그래머 C): 우선순위 처리
	//  1) 이동 명령  2) 건설 명령 수행  3) 근처 손상 건물 자동 수리  4) 주둔 유지
}

void ASFCommander::HandleDeath(AActor* DamageCauser)
{
	// 건설 명령은 유지한다. 재소환 후 이어받는다.
	// 단, 이미 개시된 건설은 지휘관과 무관하게 완성된다 (GDD §20-27).
	Super::HandleDeath(DamageCauser);

	// TODO(프로그래머 C): 핵심 건물에 재소환 요청 (티어별 20 / 50 / 70초)
}
