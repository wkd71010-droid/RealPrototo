// Copyright StrikeForge Project. All Rights Reserved.
//
// 건설 슬롯 (GDD §9)
// 레벨에 배치하고 SlotIndex / OwnerSide / Zone 만 채워서 넘긴다.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SFTypes.h"
#include "SFBuildSlot.generated.h"

class UDecalComponent;
class UBillboardComponent;
class ASFProductionBuilding;

UCLASS()
class CROPOUTSAMPLEPROJECT_API ASFBuildSlot : public AActor
{
	GENERATED_BODY()

public:
	ASFBuildSlot();

	// ── 컴포넌트 ────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	/** 슬롯 위치 표시. 아트 적용 후 교체 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UDecalComponent> MarkerDecal;

	/** 건물이 배치될 기준점 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> BuildPoint;

	// ── 레벨에서 채우는 값 ──────────────────────────────
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Slot", meta = (ClampMin = "0"))
	int32 SlotIndex = 0;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Slot")
	ESFSide OwnerSide = ESFSide::Player;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Slot")
	ESFSlotZone Zone = ESFSlotZone::Mid;

	/** false 면 스테이지 데이터로 개방될 때까지 사용 불가 */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Slot")
	bool bUnlockedAtStart = true;

	// ── 런타임 상태 (구현: 프로그래머 C) ────────────────
	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	ESFSlotState SlotState = ESFSlotState::Available;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	TObjectPtr<ASFProductionBuilding> CurrentBuilding;

	/** 잔해 잔여 시간. GDD §20-20 기준 5초 */
	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	float RubbleTimeRemaining = 0.f;

	// ── 인터페이스 ──────────────────────────────────────
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Slot")
	bool IsBuildable() const;

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Slot")
	void SetSlotState(ESFSlotState NewState);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Slot")
	FVector GetBuildLocation() const;

protected:
	virtual void BeginPlay() override;
};
