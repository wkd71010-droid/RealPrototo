// Copyright StrikeForge Project. All Rights Reserved.
//
// 광물지대 / 에테르 혈천 (GDD §6)
// 모든 자원 지대는 유한하다. 작업자 수 제한은 없다.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SFTypes.h"
#include "SFResourceNode.generated.h"

class UStaticMeshComponent;
class UDecalComponent;
class ASFResourceNode;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSFOnNodeDepleted, ASFResourceNode*, Node);

UCLASS()
class CROPOUTSAMPLEPROJECT_API ASFResourceNode : public AActor
{
	GENERATED_BODY()

public:
	ASFResourceNode();

	// ── 컴포넌트 ────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> NodeMesh;

	/** 일꾼이 실제로 서는 지점 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> HarvestPoint;

	// ── 레벨에서 채우는 값 ──────────────────────────────
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Node")
	ESFResourceType ResourceType = ESFResourceType::Mineral;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Node")
	ESFNodeGrade NodeGrade = ESFNodeGrade::Rear;

	/** 어느 진영 지역인지. 자동 탐색 우선순위에 사용 */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Node")
	ESFSide TerritorySide = ESFSide::Player;

	/** GDD §6.1 — 후방 1000 / 중간 2000 / 중앙 3000 / 혈천 2000 */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Node", meta = (ClampMin = "0"))
	int32 MaxAmount = 1000;

	/** GDD §6.1 — 후방 5 / 중간 10 / 중앙 24 / 혈천 10 */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Node", meta = (ClampMin = "1"))
	int32 CarryPerTrip = 5;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Node", meta = (ClampMin = "0.1"))
	float MineTime = 2.5f;

	// ── 런타임 (구현: 프로그래머 B) ─────────────────────
	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	int32 CurrentAmount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	ESFDepletionStage DepletionStage = ESFDepletionStage::Normal;

	/** 현재 이 지대에 배정된 일꾼 수. 상한 없음 (GDD §6.4) */
	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	int32 AssignedWorkerCount = 0;

	UPROPERTY(BlueprintAssignable, Category = "StrikeForge|Events")
	FSFOnNodeDepleted OnNodeDepleted;

	// ── 인터페이스 ──────────────────────────────────────
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Node")
	bool IsDepleted() const { return CurrentAmount <= 0; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Node")
	float GetRemainingRatio() const;

	/** 실제 채취량 반환. 잔량보다 클 수 없다. */
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Node")
	int32 ExtractResource();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Node")
	FVector GetHarvestLocation() const;

	/** 잔량에 따른 시각 변화 (GDD §6.5) — TA 파트가 구현부를 채운다 */
	UFUNCTION(BlueprintImplementableEvent, Category = "StrikeForge|Node")
	void OnDepletionStageChanged(ESFDepletionStage NewStage, float RemainingRatio);

protected:
	virtual void BeginPlay() override;
	void UpdateDepletionStage();
};
