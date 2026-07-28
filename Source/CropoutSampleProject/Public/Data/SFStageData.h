// Copyright StrikeForge Project. All Rights Reserved.
//
// 스테이지 프레임워크 (GDD §17)
// 레벨 디자이너가 코드 수정 없이 데이터만 바꿔 스테이지를 구성한다.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SFTypes.h"
#include "SFStageData.generated.h"

UCLASS(BlueprintType)
class CROPOUTSAMPLEPROJECT_API USFStageData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// ── 기본 ────────────────────────────────────────────
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "01 Basic")
	FText StageName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "01 Basic", meta = (MultiLine = "true"))
	FText BriefingText;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "01 Basic")
	TSoftObjectPtr<UWorld> Map;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "01 Basic")
	ESFFaction PlayerFaction = ESFFaction::Beast;

	/** 최종 스테이지에서만 true (GDD §20-35) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "01 Basic")
	bool bAllowFactionChoice = false;

	// ── 시작 조건 ───────────────────────────────────────
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "02 Start")
	int32 StartMineral = SFRules::StartMineral;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "02 Start")
	int32 StartAether = SFRules::StartAether;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "02 Start")
	int32 StartWorkers = SFRules::StartWorkers;

	// ── 콘텐츠 제한 ─────────────────────────────────────
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "03 Content")
	TArray<FName> AllowedBuildingIDs;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "03 Content")
	TArray<FName> AllowedUnitIDs;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "03 Content", meta = (ClampMin = "1", ClampMax = "3"))
	int32 TierLimit = 2;

	// ── 맵 변형 ─────────────────────────────────────────
	/** 시작 시 개방할 건설 슬롯 인덱스. 비우면 전체 개방 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "04 MapVariation")
	TArray<int32> UnlockedPlayerSlotIndices;

	/** 자원 지대 매장량 배율 — 후방 조기 고갈 같은 변형에 사용 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "04 MapVariation")
	TMap<ESFNodeGrade, float> NodeAmountMultiplier;

	// ── 적 설정 ─────────────────────────────────────────
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "05 Enemy")
	int32 EnemyStartMineral = 180;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "05 Enemy")
	int32 EnemyStartWorkers = 3;

	/** 0.5 = 소극적, 1.0 = 표준, 1.5 = 공격적 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "05 Enemy", meta = (ClampMin = "0.1"))
	float EnemyAggression = 1.f;

	/** 웨이브 종료마다 적에게 지급하는 추가 광물 (GDD §20-33) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "05 Enemy")
	int32 EnemyWaveGrantMineral = 70;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "05 Enemy")
	int32 EnemyWaveGrantIncrement = 30;

	// ── 진행 / 판정 ─────────────────────────────────────
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "06 Flow")
	float WaveInterval = SFRules::WaveInterval;

	/** 0 이면 제한 시간 없음 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "06 Flow")
	float TimeLimit = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "07 Objective")
	ESFVictoryCondition VictoryCondition = ESFVictoryCondition::DestroyEnemyCore;

	/** 수집형·생존형 목표의 목표치 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "07 Objective")
	int32 VictoryTargetValue = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "07 Objective")
	TArray<FName> ProtectTargetTags;
};
