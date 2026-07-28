// Copyright StrikeForge Project. All Rights Reserved.
//
// 유닛이 따라 이동하는 라인 (GDD §13.1)
// 레벨에서 스플라인 포인트만 찍어두면 프로그래머 A 가 이동 로직을 붙인다.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SFTypes.h"
#include "SFLanePath.generated.h"

class USplineComponent;

UCLASS()
class CROPOUTSAMPLEPROJECT_API ASFLanePath : public AActor
{
	GENERATED_BODY()

public:
	ASFLanePath();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USplineComponent> Spline;

	/** 스플라인 시작점이 어느 진영 쪽인지 */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Lane")
	ESFSide StartSide = ESFSide::Player;

	/** 유닛이 라인에서 벗어날 수 있는 좌우 폭 (cm) */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Lane")
	float LaneHalfWidth = 825.f;

	/** 진행 방향 기준 위치 반환. Alpha 0=아군, 1=적군 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Lane")
	FVector GetPointAtAlpha(float Alpha) const;
};
