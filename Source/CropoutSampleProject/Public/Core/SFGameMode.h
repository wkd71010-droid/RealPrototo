// Copyright StrikeForge Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SFTypes.h"
#include "SFGameMode.generated.h"

class USFStageData;
class UDataTable;

UCLASS()
class CROPOUTSAMPLEPROJECT_API ASFGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ASFGameMode();

	/** 이 레벨에서 사용할 스테이지 정의 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "StrikeForge|Stage")
	TObjectPtr<USFStageData> StageData;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "StrikeForge|Data")
	TObjectPtr<UDataTable> UnitTable;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "StrikeForge|Data")
	TObjectPtr<UDataTable> BuildingTable;

	/** StageData 가 bAllowFactionChoice 인 경우 선택 결과가 여기 들어온다 */
	UPROPERTY(BlueprintReadWrite, Category = "StrikeForge|Stage")
	ESFFaction PlayerFaction = ESFFaction::Beast;

	// ── 조회 헬퍼 (구현: 프로그래머 C) ──────────────────
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Data")
	bool GetUnitRow(FName UnitID, FSFUnitRow& OutRow) const;

	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Data")
	bool GetBuildingRow(FName BuildingID, FSFBuildingRow& OutRow) const;

protected:
	virtual void BeginPlay() override;

	/** StageData 를 GameState 초기값으로 적용 */
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Stage")
	void ApplyStageData();
};
