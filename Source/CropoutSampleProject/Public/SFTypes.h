// Copyright StrikeForge Project. All Rights Reserved.
//
// STRIKE FORGE 공통 타입 정의
// GDD v1.3 §2 용어 정의 / §20 확정 규칙 대응
//
// 주의: 수치는 여기에 하드코딩하지 않는다. 아래 SFRules 는 "기본값" 이며
//       실제 밸런스는 DataTable(DT_Units / DT_Buildings) 과 StageData 에서 읽는다.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "SFTypes.generated.h"

/** 진영 (GDD §2) — 에테르는 자원 이름이며 진영명은 Ethereal 이다 */
UENUM(BlueprintType)
enum class ESFFaction : uint8
{
	Beast		UMETA(DisplayName = "비스트"),
	Ethereal	UMETA(DisplayName = "에테리얼")
};

/** 소속 */
UENUM(BlueprintType)
enum class ESFSide : uint8
{
	Player		UMETA(DisplayName = "플레이어"),
	Enemy		UMETA(DisplayName = "적"),
	Neutral		UMETA(DisplayName = "중립")
};

/** 유닛 역할 — 공격 우선순위와 건물 강화 효과를 결정한다 (GDD §11.2 / §13.2) */
UENUM(BlueprintType)
enum class ESFUnitRole : uint8
{
	Charge		UMETA(DisplayName = "돌격"),
	Assassin	UMETA(DisplayName = "암살"),
	Siege		UMETA(DisplayName = "공성"),
	Defense		UMETA(DisplayName = "방어"),
	Splash		UMETA(DisplayName = "광역")
};

/** 자원 종류 */
UENUM(BlueprintType)
enum class ESFResourceType : uint8
{
	Mineral		UMETA(DisplayName = "광물"),
	Aether		UMETA(DisplayName = "에테르")
};

/** 자원 지대 등급 (GDD §6.1) */
UENUM(BlueprintType)
enum class ESFNodeGrade : uint8
{
	Rear		UMETA(DisplayName = "후방 광물지대"),
	Mid			UMETA(DisplayName = "중간 광물지대"),
	Front		UMETA(DisplayName = "중앙 인접 광물지대"),
	AetherVein	UMETA(DisplayName = "에테르 혈천")
};

/** 자원 지대 고갈 단계 — 시각 표현용 (GDD §6.5) */
UENUM(BlueprintType)
enum class ESFDepletionStage : uint8
{
	Normal		UMETA(DisplayName = "정상"),
	Reduced		UMETA(DisplayName = "감소"),
	NearlyEmpty	UMETA(DisplayName = "거의 고갈"),
	Depleted	UMETA(DisplayName = "고갈")
};

/** 건설 슬롯 구역 (GDD §9.3) */
UENUM(BlueprintType)
enum class ESFSlotZone : uint8
{
	Rear			UMETA(DisplayName = "후방"),
	Mid				UMETA(DisplayName = "중간"),
	Front			UMETA(DisplayName = "전방"),
	EnemyTerritory	UMETA(DisplayName = "상대 지역")
};

/** 건설 슬롯 상태 (GDD §9.2) */
UENUM(BlueprintType)
enum class ESFSlotState : uint8
{
	Available		UMETA(DisplayName = "사용 가능"),
	Reserved		UMETA(DisplayName = "건설 예약"),
	Constructing	UMETA(DisplayName = "건설 중"),
	Occupied		UMETA(DisplayName = "건물 사용 중"),
	Rubble			UMETA(DisplayName = "잔해 존재")
};

/** 건물 강화 타입 (GDD §11.2) */
UENUM(BlueprintType)
enum class ESFUpgradeType : uint8
{
	Charge		UMETA(DisplayName = "생산 개체 수 증가"),
	Assassin	UMETA(DisplayName = "이동 속도 증가"),
	Siege		UMETA(DisplayName = "공격력 증가"),
	Defense		UMETA(DisplayName = "체력·방어력 증가"),
	Splash		UMETA(DisplayName = "공격 범위 증가")
};

/** 타겟 분류 — 전투 우선순위 판정용 (GDD §13.2) */
UENUM(BlueprintType)
enum class ESFTargetClass : uint8
{
	CombatUnit			UMETA(DisplayName = "전투 유닛"),
	Commander			UMETA(DisplayName = "지휘관"),
	ProductionBuilding	UMETA(DisplayName = "생산 건물"),
	Worker				UMETA(DisplayName = "일꾼"),
	CoreBuilding		UMETA(DisplayName = "핵심 건물")
};

/** 지휘관 스킬 슬롯 (GDD §8.5) */
UENUM(BlueprintType)
enum class ESFCommanderSkill : uint8
{
	MiningSupport		UMETA(DisplayName = "채굴 지원 (T1)"),
	ProductionSupport	UMETA(DisplayName = "생산 지원 (T2)"),
	CombatSupport		UMETA(DisplayName = "전투 지원 (T3)")
};

/** 승리 조건 (GDD §17.2) */
UENUM(BlueprintType)
enum class ESFVictoryCondition : uint8
{
	DestroyEnemyCore	UMETA(DisplayName = "적 핵심 건물 파괴"),
	SurviveDuration		UMETA(DisplayName = "일정 시간 생존"),
	DestroyTargets		UMETA(DisplayName = "특정 생산 건물 파괴"),
	CollectMineral		UMETA(DisplayName = "광물 수집"),
	CollectAether		UMETA(DisplayName = "에테르 수집"),
	ProtectBuilding		UMETA(DisplayName = "특정 건물 보호"),
	DefeatBoss			UMETA(DisplayName = "보스 처치")
};

/**
 * 유닛 데이터 행 — DT_Units
 * 밸런스 오너(레벨 디자인 B)가 편집한다. 코드에서 값을 덮어쓰지 말 것.
 */
USTRUCT(BlueprintType)
struct CROPOUTSAMPLEPROJECT_API FSFUnitRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	ESFFaction Faction = ESFFaction::Beast;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity", meta = (ClampMin = "1", ClampMax = "3"))
	int32 Tier = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	ESFUnitRole Role = ESFUnitRole::Defense;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float MaxHP = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float Attack = 10.f;

	/** cm 단위 (1 프로토 유닛 = 150cm) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float AttackRange = 270.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float AttackCooldown = 1.f;

	/** cm/s 단위 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float MoveSpeed = 390.f;

	/** 받는 피해 감소 비율 0~1 (보호막) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat", meta = (ClampMin = "0.0", ClampMax = "0.9"))
	float Armor = 0.f;

	/** 대상 피해 감소를 무시하는 비율 0~1 (관통) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat", meta = (ClampMin = "0.0", ClampMax = "0.9"))
	float Penetration = 0.f;

	/** 0 이면 광역 없음. cm 단위 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float SplashRadius = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
	TSoftClassPtr<AActor> UnitClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual", meta = (MultiLine = "true"))
	FText Description;
};

/**
 * 생산 건물 데이터 행 — DT_Buildings
 */
USTRUCT(BlueprintType)
struct CROPOUTSAMPLEPROJECT_API FSFBuildingRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	ESFFaction Faction = ESFFaction::Beast;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity", meta = (ClampMin = "1", ClampMax = "3"))
	int32 Tier = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cost")
	int32 CostMineral = 70;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cost")
	int32 CostAether = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cost")
	float BuildTime = 6.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
	float MaxHP = 400.f;

	/** DT_Units 의 RowName */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Production")
	FName ProduceUnitID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Production")
	float ProduceInterval = 8.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Production", meta = (ClampMin = "1"))
	int32 ProduceCount = 1;

	/** 강화 효과 종류 — 생산 유닛의 역할에 맞춰 지정한다 (GDD §11.2) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	ESFUpgradeType UpgradeType = ESFUpgradeType::Defense;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	FText UpgradeDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
	TSoftClassPtr<AActor> BuildingClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual", meta = (MultiLine = "true"))
	FText Description;
};

/**
 * GDD §20 확정 규칙의 기본값.
 * 스테이지 데이터가 값을 덮어쓸 수 있으므로 로직에서 직접 참조하지 말고
 * GameState / StageData 를 경유할 것.
 */
namespace SFRules
{
	/** 1 프로토타입 유닛 = 150cm. 이 값을 바꾸면 모든 좌표와 이동 속도를 재환산해야 한다. */
	static constexpr float UnitToCm = 150.f;

	static constexpr int32 StartMineral = 150;
	static constexpr int32 StartAether = 0;
	static constexpr int32 StartWorkers = 3;

	static constexpr int32 WorkerCost = 60;
	static constexpr float WorkerBuildTime = 15.f;
	static constexpr int32 WorkerCap = 15;

	static constexpr float SellRefundRate = 0.70f;
	static constexpr float RubbleDuration = 5.f;
	static constexpr int32 KillBuildingReward = 50;

	/** 초당 건물 건설 비용의 5% */
	static constexpr float RepairCostRatePerSec = 0.05f;

	static constexpr float WaveInterval = 45.f;

	/** 티어별 지휘관 재소환 시간 (GDD §8.4) */
	static constexpr float CommanderRespawnT1 = 20.f;
	static constexpr float CommanderRespawnT2 = 50.f;
	static constexpr float CommanderRespawnT3 = 70.f;
}
