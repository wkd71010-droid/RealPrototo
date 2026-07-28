// Copyright StrikeForge Project. All Rights Reserved.
//
// 핵심 건물 (GDD §10.1)
// 일꾼 생산 · 지휘관 재소환 · 자원 하역 지점. 파괴되면 패배.

#pragma once

#include "CoreMinimal.h"
#include "Actors/SFBuildingBase.h"
#include "SFCoreBuilding.generated.h"

class ASFWorker;
class ASFCommander;

UCLASS()
class CROPOUTSAMPLEPROJECT_API ASFCoreBuilding : public ASFBuildingBase
{
	GENERATED_BODY()

public:
	ASFCoreBuilding();

	// ── 스폰·하역 지점 ──────────────────────────────────
	/** 일꾼이 자원을 내려놓는 지점 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> DropOffPoint;

	/** 일꾼·지휘관이 생성되는 지점 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> SpawnPoint;

	// ── 클래스 지정 ─────────────────────────────────────
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "01 Spawn")
	TSubclassOf<ASFWorker> WorkerClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "01 Spawn")
	TSubclassOf<ASFCommander> CommanderClass;

	// ── 일꾼 생산 큐 (GDD §7.1) ─────────────────────────
	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	int32 WorkerQueueCount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	float WorkerBuildTimeRemaining = 0.f;

	/** 지휘관 재소환 잔여 시간. 0 이면 생존 중 */
	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	float CommanderRespawnRemaining = 0.f;

	// ── 인터페이스 (구현: 프로그래머 B / C) ─────────────
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Core")
	bool EnqueueWorker();

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Core")
	void RequestCommanderRespawn(int32 CurrentTier);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Core")
	FVector GetDropOffLocation() const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Core")
	FVector GetSpawnLocation() const;

	virtual ESFTargetClass GetTargetClass_Implementation() const override
	{
		return ESFTargetClass::CoreBuilding;
	}

protected:
	virtual void HandleDestroyed(AActor* DamageCauser) override;
};
