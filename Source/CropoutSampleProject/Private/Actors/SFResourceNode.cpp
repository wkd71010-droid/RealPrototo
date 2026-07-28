// Copyright StrikeForge Project. All Rights Reserved.

#include "Actors/SFResourceNode.h"
#include "Components/StaticMeshComponent.h"

ASFResourceNode::ASFResourceNode()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	NodeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("NodeMesh"));
	NodeMesh->SetupAttachment(Root);
	NodeMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	HarvestPoint = CreateDefaultSubobject<USceneComponent>(TEXT("HarvestPoint"));
	HarvestPoint->SetupAttachment(Root);
	HarvestPoint->ComponentTags.Add(TEXT("HarvestPoint"));
}

void ASFResourceNode::BeginPlay()
{
	Super::BeginPlay();

	CurrentAmount = MaxAmount;
	Tags.Add(TEXT("Type.ResourceNode"));
	UpdateDepletionStage();
}

float ASFResourceNode::GetRemainingRatio() const
{
	return MaxAmount > 0 ? static_cast<float>(CurrentAmount) / static_cast<float>(MaxAmount) : 0.f;
}

int32 ASFResourceNode::ExtractResource()
{
	if (CurrentAmount <= 0)
	{
		return 0;
	}

	const int32 Taken = FMath::Min(CarryPerTrip, CurrentAmount);
	CurrentAmount -= Taken;

	UpdateDepletionStage();

	if (CurrentAmount <= 0)
	{
		OnNodeDepleted.Broadcast(this);
	}

	return Taken;
}

FVector ASFResourceNode::GetHarvestLocation() const
{
	return HarvestPoint ? HarvestPoint->GetComponentLocation() : GetActorLocation();
}

void ASFResourceNode::UpdateDepletionStage()
{
	const float Ratio = GetRemainingRatio();

	ESFDepletionStage NewStage = ESFDepletionStage::Normal;
	if (Ratio <= 0.f)			NewStage = ESFDepletionStage::Depleted;
	else if (Ratio <= 0.25f)	NewStage = ESFDepletionStage::NearlyEmpty;
	else if (Ratio <= 0.6f)		NewStage = ESFDepletionStage::Reduced;

	if (NewStage != DepletionStage)
	{
		DepletionStage = NewStage;
		OnDepletionStageChanged(NewStage, Ratio);
	}
}
