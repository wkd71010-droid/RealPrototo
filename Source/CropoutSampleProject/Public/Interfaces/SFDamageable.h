// Copyright StrikeForge Project. All Rights Reserved.
//
// 전투 타겟팅은 클래스 캐스팅이 아니라 이 인터페이스를 통한다.
// 유닛 / 건물 / 지휘관 / 일꾼을 하나의 코드로 처리하기 위한 규약이다.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SFTypes.h"
#include "SFDamageable.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class USFDamageable : public UInterface
{
	GENERATED_BODY()
};

class CROPOUTSAMPLEPROJECT_API ISFDamageable
{
	GENERATED_BODY()

public:
	/** 피해 적용. 방어력·관통 계산은 구현체가 담당한다. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "StrikeForge|Combat")
	void ApplyCombatDamage(float RawDamage, float Penetration, AActor* DamageCauser);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "StrikeForge|Combat")
	ESFSide GetSide() const;

	/** 공격 우선순위 판정용 분류 (GDD §13.2) */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "StrikeForge|Combat")
	ESFTargetClass GetTargetClass() const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "StrikeForge|Combat")
	bool IsValidTarget() const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "StrikeForge|Combat")
	float GetHealthPercent() const;
};
