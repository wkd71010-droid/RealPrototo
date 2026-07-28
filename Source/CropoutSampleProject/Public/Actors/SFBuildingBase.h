// Copyright StrikeForge Project. All Rights Reserved.
//
// 핵심 건물 / 생산 건물 공통 베이스.
// 전투 인터페이스를 여기서 구현해 두면 파생 클래스는 신경 쓰지 않아도 된다.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SFTypes.h"
#include "Interfaces/SFDamageable.h"
#include "Interfaces/SFSelectable.h"
#include "SFBuildingBase.generated.h"

class UStaticMeshComponent;
class UWidgetComponent;

UCLASS(Abstract)
class CROPOUTSAMPLEPROJECT_API ASFBuildingBase : public AActor, public ISFDamageable, public ISFSelectable
{
	GENERATED_BODY()

public:
	ASFBuildingBase();

	// ── 컴포넌트 ────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BuildingMesh;

	/** 체력 바 등 월드 UI. UI 파트가 위젯을 지정한다 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UWidgetComponent> StatusWidget;

	// ── 공통 값 ─────────────────────────────────────────
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "01 Building")
	ESFSide OwnerSide = ESFSide::Player;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "01 Building")
	float MaxHP = 400.f;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	float CurrentHP = 400.f;

	UPROPERTY(BlueprintReadOnly, Category = "02 Runtime")
	bool bDestroyed = false;

	// ── ISFDamageable ───────────────────────────────────
	virtual void ApplyCombatDamage_Implementation(float RawDamage, float Penetration, AActor* DamageCauser) override;
	virtual ESFSide GetSide_Implementation() const override { return OwnerSide; }
	virtual ESFTargetClass GetTargetClass_Implementation() const override;
	virtual bool IsValidTarget_Implementation() const override { return !bDestroyed; }
	virtual float GetHealthPercent_Implementation() const override;

	// ── ISFSelectable ───────────────────────────────────
	virtual void OnSelected_Implementation() override;
	virtual void OnDeselected_Implementation() override;
	virtual FSFSelectionInfo GetSelectionInfo_Implementation() const override;

	// ── 수리 (GDD §8.3) ─────────────────────────────────
	UFUNCTION(BlueprintCallable, Category = "StrikeForge|Building")
	void RepairBy(float HealAmount);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "StrikeForge|Building")
	bool NeedsRepair() const { return !bDestroyed && CurrentHP < MaxHP; }

	/** 파괴 연출. TA 파트가 구현부를 채운다 */
	UFUNCTION(BlueprintImplementableEvent, Category = "StrikeForge|Building")
	void OnBuildingDestroyed();

protected:
	virtual void BeginPlay() override;
	virtual void HandleDestroyed(AActor* DamageCauser);
};
