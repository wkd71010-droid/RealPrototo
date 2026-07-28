// Copyright StrikeForge Project. All Rights Reserved.
//
// Enhanced Input 액션만 연결하고 로직은 비워둔다.
// 좌클릭 = 선택/건설 지정, 우클릭 = 지휘관 이동/일꾼 파견 (GDD §7.3 / §8.2)

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SFTypes.h"
#include "SFPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class ASFCommander;

UCLASS()
class CROPOUTSAMPLEPROJECT_API ASFPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ASFPlayerController();

	// ── Enhanced Input ──────────────────────────────────
	UPROPERTY(EditDefaultsOnly, Category = "StrikeForge|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "StrikeForge|Input")
	TObjectPtr<UInputAction> IA_Select;

	UPROPERTY(EditDefaultsOnly, Category = "StrikeForge|Input")
	TObjectPtr<UInputAction> IA_Command;

	UPROPERTY(EditDefaultsOnly, Category = "StrikeForge|Input")
	TObjectPtr<UInputAction> IA_Skill1;

	UPROPERTY(EditDefaultsOnly, Category = "StrikeForge|Input")
	TObjectPtr<UInputAction> IA_Skill2;

	UPROPERTY(EditDefaultsOnly, Category = "StrikeForge|Input")
	TObjectPtr<UInputAction> IA_Skill3;

	UPROPERTY(EditDefaultsOnly, Category = "StrikeForge|Input")
	TObjectPtr<UInputAction> IA_CameraPan;

	UPROPERTY(EditDefaultsOnly, Category = "StrikeForge|Input")
	TObjectPtr<UInputAction> IA_CameraZoom;

	UPROPERTY(EditDefaultsOnly, Category = "StrikeForge|Input")
	TObjectPtr<UInputAction> IA_Cancel;

	// ── 상태 ────────────────────────────────────────────
	/** 건설 대기 중인 건물 ID. None 이면 건설 모드 아님 */
	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Build")
	FName PendingBuildingID;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Selection")
	TObjectPtr<AActor> SelectedActor;

	UPROPERTY(BlueprintReadOnly, Category = "StrikeForge|Commander")
	TObjectPtr<ASFCommander> OwnedCommander;

	// ── 인터페이스 (구현: 프로그래머 C) ─────────────────
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Build")
	void SetPendingBuilding(FName BuildingID);

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Build")
	void CancelPendingBuilding();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	// TODO(프로그래머 C): 아래 핸들러 내부 구현
	void HandleSelect();
	void HandleCommand();
	void HandleSkill(ESFCommanderSkill Skill);
	void HandleCancel();
};
