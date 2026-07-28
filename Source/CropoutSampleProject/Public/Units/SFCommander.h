// Copyright StrikeForge Project. All Rights Reserved.
//
// 지휘관 (GDD §8) — 이 게임의 핵심 유닛
// 직접 공격 불가. 이동 · 정찰 · 건설 · 수리 · 범위 버프 담당.
// 건설 개시 후에는 지휘관이 떠나거나 사망해도 건물이 완성된다 (GDD §20-27).

#pragma once

#include "CoreMinimal.h"
#include "Units/SFCharacterBase.h"
#include "SFCommander.generated.h"

class ASFBuildSlot;
class ASFBuildingBase;

/** 건설 명령 1건 */
USTRUCT(BlueprintType)
struct CROPOUTSAMPLEPROJECT_API FSFBuildOrder
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Build")
	FName BuildingID;

	UPROPERTY(BlueprintReadWrite, Category = "Build")
	TObjectPtr<ASFBuildSlot> TargetSlot = nullptr;
};

/** 스킬 런타임 상태 */
USTRUCT(BlueprintType)
struct CROPOUTSAMPLEPROJECT_API FSFSkillState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	float Duration = 12.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	float Cooldown = 30.f;

	/** 적용 범위 (cm). 프로토 11유닛 = 1650cm */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	float Radius = 1650.f;

	UPROPERTY(BlueprintReadOnly, Category = "Skill")
	float ActiveRemaining = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Skill")
	float CooldownRemaining = 0.f;
};

UCLASS()
class CROPOUTSAMPLEPROJECT_API ASFCommander : public ASFCharacterBase
{
	GENERATED_BODY()

public:
	ASFCommander();

	/** 깃대 등 시그니처 요소 부착 지점 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> BannerPoint;

	// ── 건설 ────────────────────────────────────────────
	UPROPERTY(BlueprintReadOnly, Category = "02 Build")
	TArray<FSFBuildOrder> BuildOrders;

	/** 이 거리 안에 들어오면 건설을 개시한다 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "02 Build")
	float BuildStartRange = 390.f;

	// ── 수리 (GDD §8.3) ─────────────────────────────────
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "03 Repair")
	float RepairRange = 825.f;

	/** 초당 최대 체력의 몇 %를 회복시키는가 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "03 Repair")
	float RepairHPRatePerSec = 0.10f;

	// ── 스킬 (GDD §8.5) ─────────────────────────────────
	/** 인덱스 = ESFCommanderSkill. Tier 1 스킬은 시작부터 사용 가능 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "04 Skill")
	TArray<FSFSkillState> Skills;

	// ── 이동 명령 ───────────────────────────────────────
	/** 도착 후에도 이 지점에 머문다. 자동 복귀하지 않는다 */
	UPROPERTY(BlueprintReadOnly, Category = "05 Runtime")
	FVector HoldLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "05 Runtime")
	bool bHasHoldLocation = false;

	// ── 인터페이스 ──────────────────────────────────────
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Commander")
	void IssueMoveOrder(const FVector& WorldLocation);

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Commander")
	void EnqueueBuildOrder(FName BuildingID, ASFBuildSlot* Slot);

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Commander")
	void CancelAllBuildOrders();

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Commander")
	bool TryUseSkill(ESFCommanderSkill Skill);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Commander")
	bool IsSkillActive(ESFCommanderSkill Skill) const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Commander")
	float GetSkillRadius(ESFCommanderSkill Skill) const;

	virtual ESFTargetClass GetTargetClass_Implementation() const override
	{
		return ESFTargetClass::Commander;
	}

	/** 일꾼 파견 시 지시 모션 (GDD §7.3) */
	UFUNCTION(BlueprintImplementableEvent, Category = "StrikeForge|Commander")
	void PlayCommandGesture();

	/** 스킬 발동 연출 및 범위 표시 */
	UFUNCTION(BlueprintImplementableEvent, Category = "StrikeForge|Commander")
	void OnSkillActivated(ESFCommanderSkill Skill, float Radius, int32 AffectedCount);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void HandleDeath(AActor* DamageCauser) override;
};
