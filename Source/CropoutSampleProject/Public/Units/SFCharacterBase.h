// Copyright StrikeForge Project. All Rights Reserved.
//
// 일꾼 / 지휘관 / 전투 유닛 공통 베이스.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SFTypes.h"
#include "Interfaces/SFDamageable.h"
#include "Interfaces/SFSelectable.h"
#include "SFCharacterBase.generated.h"

class UWidgetComponent;

UCLASS(Abstract)
class CROPOUTSAMPLEPROJECT_API ASFCharacterBase : public ACharacter, public ISFDamageable, public ISFSelectable
{
	GENERATED_BODY()

public:
	ASFCharacterBase();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UWidgetComponent> StatusWidget;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Unit")
	ESFSide OwnerSide = ESFSide::Player;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "01 Unit")
	float MaxHP = 100.f;

	/** 받는 피해 감소 0~1 (보호막) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "01 Unit", meta = (ClampMin = "0.0", ClampMax = "0.9"))
	float Armor = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	float CurrentHP = 100.f;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	bool bDead = false;

	/** 건물 강화로 부여되는 추가 피해 감소 */
	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	float BonusArmor = 0.f;

	// ── ISFDamageable ───────────────────────────────────
	virtual void ApplyCombatDamage_Implementation(float RawDamage, float Penetration, AActor* DamageCauser) override;
	virtual ESFSide GetSide_Implementation() const override { return OwnerSide; }
	virtual ESFTargetClass GetTargetClass_Implementation() const override;
	virtual bool IsValidTarget_Implementation() const override { return !bDead; }
	virtual float GetHealthPercent_Implementation() const override;

	// ── ISFSelectable ───────────────────────────────────
	virtual void OnSelected_Implementation() override {}
	virtual void OnDeselected_Implementation() override {}
	virtual FSFSelectionInfo GetSelectionInfo_Implementation() const override;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Unit")
	float GetEffectiveArmor() const { return FMath::Clamp(Armor + BonusArmor, 0.f, 0.9f); }

	UFUNCTION(BlueprintImplementableEvent, Category = "StrikeForge|Unit")
	void OnUnitDied();

protected:
	virtual void BeginPlay() override;
	virtual void HandleDeath(AActor* DamageCauser);
};
