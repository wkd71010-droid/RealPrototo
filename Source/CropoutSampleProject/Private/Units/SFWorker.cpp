// Copyright StrikeForge Project. All Rights Reserved.

#include "Units/SFWorker.h"
#include "Actors/SFResourceNode.h"
#include "Actors/SFCoreBuilding.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

ASFWorker::ASFWorker()
{
	PrimaryActorTick.bCanEverTick = true;

	MaxHP = 60.f;

	CarryAttachPoint = CreateDefaultSubobject<USceneComponent>(TEXT("CarryAttachPoint"));
	CarryAttachPoint->SetupAttachment(RootComponent);
	CarryAttachPoint->ComponentTags.Add(TEXT("Carry"));
	CarryAttachPoint->SetRelativeLocation(FVector(-40.f, 0.f, 40.f));

	// 일꾼 이동 속도 480cm/s (프로토 3.2 × 150)
	GetCharacterMovement()->MaxWalkSpeed = 480.f;
}

ASFResourceNode* ASFWorker::FindNearestMineralNode() const
{
	TArray<AActor*> Found;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASFResourceNode::StaticClass(), Found);

	ASFResourceNode* Best = nullptr;
	float BestDistSq = TNumericLimits<float>::Max();

	const FVector Origin = HomeCore ? HomeCore->GetActorLocation() : GetActorLocation();

	for (AActor* Actor : Found)
	{
		ASFResourceNode* Node = Cast<ASFResourceNode>(Actor);
		if (!Node || Node->IsDepleted())
		{
			continue;
		}

		// 에테르 혈천으로는 자동 이동하지 않는다 (GDD §20-4)
		if (Node->ResourceType != ESFResourceType::Mineral)
		{
			continue;
		}

		const float DistSq = FVector::DistSquared(Origin, Node->GetActorLocation());
		if (DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			Best = Node;
		}
	}

	return Best;
}

void ASFWorker::AssignToNode(ASFResourceNode* Node)
{
	if (AssignedNode)
	{
		AssignedNode->AssignedWorkerCount = FMath::Max(0, AssignedNode->AssignedWorkerCount - 1);
	}

	AssignedNode = Node;

	if (AssignedNode)
	{
		AssignedNode->AssignedWorkerCount++;
	}

	SetWorkerState(ESFWorkerState::MovingToNode);
}

void ASFWorker::SetWorkerState(ESFWorkerState NewState)
{
	WorkerState = NewState;
	// TODO(프로그래머 B): 상태 진입 처리 — 이동 명령 발행, 채굴 타이머 시작 등
}

void ASFWorker::HandleDeath(AActor* DamageCauser)
{
	// 운반 중이던 자원은 소실된다
	CarriedAmount = 0;
	OnCarryStateChanged(false, CarriedType);

	if (AssignedNode)
	{
		AssignedNode->AssignedWorkerCount = FMath::Max(0, AssignedNode->AssignedWorkerCount - 1);
		AssignedNode = nullptr;
	}

	Super::HandleDeath(DamageCauser);
}

void ASFWorker::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// TODO(프로그래머 B): 상태 머신
	//  MovingToNode → Mining → ReturningToCore → MovingToNode
	//  고갈 시 FindNearestMineralNode() 로 자동 재배정
	//  전부 고갈되면 Idle (핵심 건물 대기)
}
