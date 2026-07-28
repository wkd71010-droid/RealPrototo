// Copyright StrikeForge Project. All Rights Reserved.
//
// 일꾼 (GDD §7)
// 공격 능력 없음. 생산 즉시 가장 가까운 광물지대로 자동 이동한다.
// 에테르 혈천으로는 자동 이동하지 않는다 (GDD §20-4).

#pragma once

#include "CoreMinimal.h"
#include "Units/SFCharacterBase.h"
#include "SFWorker.generated.h"

class ASFResourceNode;
class ASFCoreBuilding;

/** 일꾼 상태 머신 (GDD §7.2) */
UENUM(BlueprintType)
enum class ESFWorkerState : uint8
{
	MovingToNode	UMETA(DisplayName = "광맥으로 이동"),
	Mining			UMETA(DisplayName = "채취 중"),
	ReturningToCore	UMETA(DisplayName = "귀환 중"),
	Idle			UMETA(DisplayName = "대기")
};

UCLASS()
class CROPOUTSAMPLEPROJECT_API ASFWorker : public ASFCharacterBase
{
	GENERATED_BODY()

public:
	ASFWorker();

	/** 운반 중인 자원 메시를 붙이는 지점 — 짐을 진 실루엣 (GDD §4.3) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> CarryAttachPoint;

	// ── 런타임 (구현: 프로그래머 B) ─────────────────────
	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	ESFWorkerState WorkerState = ESFWorkerState::MovingToNode;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	TObjectPtr<ASFResourceNode> AssignedNode;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	TObjectPtr<ASFCoreBuilding> HomeCore;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	int32 CarriedAmount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	ESFResourceType CarriedType = ESFResourceType::Mineral;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	float MiningTimeRemaining = 0.f;

	/** 채굴 지원 스킬 적용 여부 — 이속 +60% / 채굴 -40% */
	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	bool bMiningSupportActive = false;

	// ── 인터페이스 ──────────────────────────────────────
	/** 가장 가까운 채취 가능 광물지대를 찾아 배정. 혈천은 제외한다. */
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Worker")
	ASFResourceNode* FindNearestMineralNode() const;

	/** 지휘관 명령에 의한 수동 배정. 혈천도 지정할 수 있다. */
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Worker")
	void AssignToNode(ASFResourceNode* Node);

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Worker")
	void SetWorkerState(ESFWorkerState NewState);

	virtual ESFTargetClass GetTargetClass_Implementation() const override
	{
		return ESFTargetClass::Worker;
	}

	/** 운반 중 사망하면 자원이 소실된다 (GDD §20-11) */
	virtual void HandleDeath(AActor* DamageCauser) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "StrikeForge|Worker")
	void OnCarryStateChanged(bool bCarrying, ESFResourceType Type);

protected:
	virtual void Tick(float DeltaSeconds) override;
};
