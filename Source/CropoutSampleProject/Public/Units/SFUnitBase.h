// Copyright StrikeForge Project. All Rights Reserved.
//
// 전투 유닛 (GDD §13)
// 자동 이동·자동 교전. 플레이어가 직접 조작하지 않는다.

#pragma once

#include "CoreMinimal.h"
#include "Units/SFCharacterBase.h"
#include "SFUnitBase.generated.h"

class ASFLanePath;

UCLASS()
class CROPOUTSAMPLEPROJECT_API ASFUnitBase : public ASFCharacterBase
{
	GENERATED_BODY()

public:
	ASFUnitBase();

	/** DT_Units 의 RowName. 스폰 시 건물이 지정한다 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "01 Unit")
	FName UnitID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "01 Unit")
	ESFUnitRole UnitRole = ESFUnitRole::Defense;

	// ── 전투 수치 (DT_Units 에서 주입) ──────────────────
	UPROPERTY(BlueprintReadOnly, Category = "02 Combat")
	float Attack = 10.f;

	UPROPERTY(BlueprintReadOnly, Category = "02 Combat")
	float AttackRange = 270.f;

	UPROPERTY(BlueprintReadOnly, Category = "02 Combat")
	float AttackCooldown = 1.f;

	UPROPERTY(BlueprintReadOnly, Category = "02 Combat")
	float Penetration = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "02 Combat")
	float SplashRadius = 0.f;

	/** 지휘관 전투 지원 스킬 등으로 곱해지는 공격 배율 */
	UPROPERTY(BlueprintReadOnly, Category = "03 Runtime")
	float AttackMultiplier = 1.f;

	UPROPERTY(BlueprintReadOnly, Category = "03 Runtime")
	TObjectPtr<AActor> CurrentTarget;

	UPROPERTY(BlueprintReadOnly, Category = "03 Runtime")
	float AttackCooldownRemaining = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "03 Runtime")
	TObjectPtr<ASFLanePath> AssignedLane;

	/** 교전 반경 (GDD §13.2 — 프로토 7유닛 = 1050cm) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "02 Combat")
	float AggroRadius = 1050.f;

	// ── 인터페이스 (구현: 프로그래머 A) ─────────────────
	/** DT_Units 행으로 능력치를 주입한다 */
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Unit")
	void InitializeFromRow(const FSFUnitRow& Row);

	/** 역할별 공격 우선순위에 따라 대상 탐색 (GDD §13.2) */
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Combat")
	AActor* FindBestTarget();

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Combat")
	void PerformAttack(AActor* Target);

	/** 이 역할이 생산 건물보다 일꾼을 먼저 노리는가 (GDD §20-31) */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Combat")
	bool PrefersWorkerOverBuilding() const;

	virtual ESFTargetClass GetTargetClass_Implementation() const override
	{
		return ESFTargetClass::CombatUnit;
	}

protected:
	virtual void Tick(float DeltaSeconds) override;
};
