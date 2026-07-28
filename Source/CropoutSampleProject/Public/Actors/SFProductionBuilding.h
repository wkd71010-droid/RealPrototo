// Copyright StrikeForge Project. All Rights Reserved.
//
// 생산 건물 (GDD §10.2 / §11)
// 유닛 생산 비용 없이 주기마다 자동 생산한다. 파괴되면 즉시 생산 중단.

#pragma once

#include "CoreMinimal.h"
#include "Actors/SFBuildingBase.h"
#include "SFProductionBuilding.generated.h"

class ASFBuildSlot;

UCLASS()
class CROPOUTSAMPLEPROJECT_API ASFProductionBuilding : public ASFBuildingBase
{
	GENERATED_BODY()

public:
	ASFProductionBuilding();

	/** 생산 유닛이 나오는 지점. 아트 교체와 무관하게 유지된다 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> UnitSpawnPoint;

	// ── 데이터 참조 ─────────────────────────────────────
	/** DT_Buildings 의 RowName */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "01 Building")
	FName BuildingID;

	UPROPERTY(BlueprintReadOnly, Category = "01 Building")
	TObjectPtr<ASFBuildSlot> OwningSlot;

	// ── 런타임 (구현: 프로그래머 C) ─────────────────────
	/** 0 보다 크면 건설 중. 이 동안 생산하지 않는다 */
	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	float ConstructionTimeRemaining = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	float ProductionTimeRemaining = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	bool bProductionPaused = false;

	/** 0 = 기본, 1 = 강화됨. 강화는 건물당 1회 */
	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	int32 UpgradeLevel = 0;

	// ── 인터페이스 ──────────────────────────────────────
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Production")
	void StartConstruction(float BuildTime);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Production")
	bool IsUnderConstruction() const { return ConstructionTimeRemaining > 0.f; }

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Production")
	void ToggleProduction();

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Production")
	bool ApplyUpgrade();

	/** 지휘관 생산 지원 스킬 — 남은 대기 시간을 즉시 단축 (GDD §8.5) */
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Production")
	void AccelerateProduction(float Ratio);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Production")
	FVector GetUnitSpawnLocation() const;

	/** 건설 진행 표현(스캐폴드 → 완성). TA 파트가 구현부를 채운다 */
	UFUNCTION(BlueprintImplementableEvent, Category = "StrikeForge|Production")
	void OnConstructionProgress(float Progress01);

	/** 생산 순간 스쿼시&스트레치 연출 */
	UFUNCTION(BlueprintImplementableEvent, Category = "StrikeForge|Production")
	void OnUnitProduced();
};
