// Copyright StrikeForge Project. All Rights Reserved.
//
// UI 파트는 이 클래스의 변수만 바인딩하면 된다.
// 값을 채우는 책임은 프로그래머 C(운영 오너)에게 있다.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "SFTypes.h"
#include "SFGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSFOnResourceChanged, int32, Mineral, int32, Aether);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSFOnTierChanged, int32, NewTier);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSFOnWaveChanged, int32, NewWave);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSFOnStageFinished, bool, bVictory);

UCLASS()
class CROPOUTSAMPLEPROJECT_API ASFGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	ASFGameState();

	// ── 플레이어 자원 ───────────────────────────────────
	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Resource")
	int32 PlayerMineral = SFRules::StartMineral;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Resource")
	int32 PlayerAether = SFRules::StartAether;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Resource")
	int32 PlayerWorkerCount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Resource")
	int32 PlayerWorkerQueued = 0;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Progress")
	int32 PlayerTier = 1;

	// ── 적 상황 (읽을 수 있는 AI — GDD §15) ─────────────
	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Enemy")
	int32 EnemyMineral = 0;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Enemy")
	int32 EnemyAether = 0;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Enemy")
	int32 EnemyTier = 1;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Enemy")
	int32 EnemyWorkerCount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Enemy")
	int32 EnemyBuildingCount = 0;

	// ── 진행 ────────────────────────────────────────────
	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Wave")
	int32 WaveIndex = 1;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Wave")
	float WaveTimeRemaining = SFRules::WaveInterval;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Wave")
	float StageElapsedTime = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Wave")
	bool bStageFinished = false;

	// ── 이벤트 (UI 바인딩용) ────────────────────────────
	UPROPERTY(BlueprintAssignable, Category = "StrikeForge|Events")
	FSFOnResourceChanged OnResourceChanged;

	UPROPERTY(BlueprintAssignable, Category = "StrikeForge|Events")
	FSFOnTierChanged OnTierChanged;

	UPROPERTY(BlueprintAssignable, Category = "StrikeForge|Events")
	FSFOnWaveChanged OnWaveChanged;

	UPROPERTY(BlueprintAssignable, Category = "StrikeForge|Events")
	FSFOnStageFinished OnStageFinished;

	// ── 접근자 (구현: 프로그래머 C) ─────────────────────
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Resource")
	bool CanAfford(int32 Mineral, int32 Aether) const;

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Resource")
	bool SpendResource(int32 Mineral, int32 Aether);

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Resource")
	void AddResource(int32 Mineral, int32 Aether, ESFSide Side);
};
