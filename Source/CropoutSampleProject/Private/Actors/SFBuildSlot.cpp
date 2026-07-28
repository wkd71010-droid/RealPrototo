// Copyright StrikeForge Project. All Rights Reserved.

#include "Actors/SFBuildSlot.h"
#include "Components/DecalComponent.h"

ASFBuildSlot::ASFBuildSlot()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	MarkerDecal = CreateDefaultSubobject<UDecalComponent>(TEXT("MarkerDecal"));
	MarkerDecal->SetupAttachment(Root);
	MarkerDecal->DecalSize = FVector(64.f, 210.f, 210.f);
	MarkerDecal->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));

	BuildPoint = CreateDefaultSubobject<USceneComponent>(TEXT("BuildPoint"));
	BuildPoint->SetupAttachment(Root);
	BuildPoint->ComponentTags.Add(TEXT("BuildPoint"));
}

void ASFBuildSlot::BeginPlay()
{
	Super::BeginPlay();

	Tags.Add(OwnerSide == ESFSide::Player ? TEXT("Side.Player") : TEXT("Side.Enemy"));
	Tags.Add(TEXT("Type.BuildSlot"));

	SlotState = bUnlockedAtStart ? ESFSlotState::Available : ESFSlotState::Reserved;
}

bool ASFBuildSlot::IsBuildable() const
{
	return SlotState == ESFSlotState::Available && CurrentBuilding == nullptr;
}

void ASFBuildSlot::SetSlotState(ESFSlotState NewState)
{
	SlotState = NewState;
	// TODO(프로그래머 C): 상태별 데칼 색상 / 고스트 표시 갱신
}

FVector ASFBuildSlot::GetBuildLocation() const
{
	return BuildPoint ? BuildPoint->GetComponentLocation() : GetActorLocation();
}
