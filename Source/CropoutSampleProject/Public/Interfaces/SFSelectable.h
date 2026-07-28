// Copyright StrikeForge Project. All Rights Reserved.
//
// 좌클릭 선택 대상이 구현한다. UI 파트는 GetSelectionInfo 만 바인딩하면 된다.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SFSelectable.generated.h"

/** 선택 패널에 표시할 정보 묶음 */
USTRUCT(BlueprintType)
struct CROPOUTSAMPLEPROJECT_API FSFSelectionInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Selection")
	FText DisplayName;

	UPROPERTY(BlueprintReadWrite, Category = "Selection")
	FText Description;

	UPROPERTY(BlueprintReadWrite, Category = "Selection")
	float HealthPercent = 1.f;

	UPROPERTY(BlueprintReadWrite, Category = "Selection")
	bool bOwnedByPlayer = false;

	/** 강화·판매·생산정지 버튼 노출 여부 */
	UPROPERTY(BlueprintReadWrite, Category = "Selection")
	bool bCanUpgrade = false;

	UPROPERTY(BlueprintReadWrite, Category = "Selection")
	bool bCanSell = false;

	UPROPERTY(BlueprintReadWrite, Category = "Selection")
	bool bCanToggleProduction = false;
};

UINTERFACE(MinimalAPI, Blueprintable)
class USFSelectable : public UInterface
{
	GENERATED_BODY()
};

class CROPOUTSAMPLEPROJECT_API ISFSelectable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "StrikeForge|Selection")
	void OnSelected();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "StrikeForge|Selection")
	void OnDeselected();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "StrikeForge|Selection")
	FSFSelectionInfo GetSelectionInfo() const;
};
