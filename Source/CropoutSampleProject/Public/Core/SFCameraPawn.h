// Copyright StrikeForge Project. All Rights Reserved.
//
// 이번 프로토 레벨의 핵심 산출물.
// 기본값은 웹 프로토타입에서 검증된 시점을 1유닛=150cm 로 환산한 값이다.
//   위치 (0, -5550, 6900) / Pitch -52 / Yaw 90 / FOV 46
// 팀원이 값을 비교할 수 있도록 전부 EditAnywhere 로 노출한다.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "SFCameraPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class CROPOUTSAMPLEPROJECT_API ASFCameraPawn : public APawn
{
	GENERATED_BODY()

public:
	ASFCameraPawn();

	virtual void Tick(float DeltaSeconds) override;

	// ── 컴포넌트 ────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraComponent> Camera;

	// ── 시점 프리셋 ─────────────────────────────────────
	/** 카메라 내림각. 검증값 -52 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StrikeForge|View", meta = (ClampMin = "-89.0", ClampMax = "-10.0"))
	float ViewPitch = -52.f;

	/** 라인이 화면 가로로 눕도록 90 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StrikeForge|View")
	float ViewYaw = 90.f;

	/** 검증값 8850 (= sqrt(5550^2 + 6900^2)) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StrikeForge|View")
	float ArmLength = 8850.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StrikeForge|View", meta = (ClampMin = "10.0", ClampMax = "120.0"))
	float FieldOfView = 46.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StrikeForge|View")
	bool bUseOrthographic = false;

	/** 직교 투영 사용 시 가로 폭. 라인 전체(11400cm)를 담으려면 12000 이상 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StrikeForge|View")
	float OrthoWidth = 13000.f;

	// ── 이동 / 줌 ───────────────────────────────────────
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StrikeForge|Control")
	float PanSpeed = 3000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StrikeForge|Control")
	float ZoomStep = 600.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StrikeForge|Control")
	float MinArmLength = 4000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StrikeForge|Control")
	float MaxArmLength = 14000.f;

	/** 카메라가 벗어날 수 없는 범위 (플레이 영역 22500 x 5100) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StrikeForge|Control")
	FVector2D PanLimit = FVector2D(9000.f, 2500.f);

	// ── 조작 ────────────────────────────────────────────
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Control")
	void PanCamera(const FVector2D& Axis, float DeltaSeconds);

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Control")
	void ZoomCamera(float Delta);

	/** 에디터에서 값 변경 시 즉시 반영 */
	UFUNCTION(BlueprintCallable, CallInEditor, Category = "StrikeForge|View")
	void ApplyViewSettings();

#if WITH_EDITOR
	virtual void OnConstruction(const FTransform& Transform) override;
#endif
};
