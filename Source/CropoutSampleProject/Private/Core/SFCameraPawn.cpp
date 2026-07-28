// Copyright StrikeForge Project. All Rights Reserved.

#include "Core/SFCameraPawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

ASFCameraPawn::ASFCameraPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(Root);
	SpringArm->bDoCollisionTest = false;
	SpringArm->bInheritPitch = false;
	SpringArm->bInheritYaw = false;
	SpringArm->bInheritRoll = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

	ApplyViewSettings();
}

void ASFCameraPawn::ApplyViewSettings()
{
	if (SpringArm)
	{
		SpringArm->TargetArmLength = ArmLength;
		SpringArm->SetRelativeRotation(FRotator(ViewPitch, ViewYaw, 0.f));
	}

	if (Camera)
	{
		Camera->SetProjectionMode(bUseOrthographic ? ECameraProjectionMode::Orthographic
												   : ECameraProjectionMode::Perspective);
		Camera->SetFieldOfView(FieldOfView);
		Camera->SetOrthoWidth(OrthoWidth);
	}
}

#if WITH_EDITOR
void ASFCameraPawn::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	ApplyViewSettings();
}
#endif

void ASFCameraPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void ASFCameraPawn::PanCamera(const FVector2D& Axis, float DeltaSeconds)
{
	FVector Loc = GetActorLocation();
	Loc.X = FMath::Clamp(Loc.X + Axis.X * PanSpeed * DeltaSeconds, -PanLimit.X, PanLimit.X);
	Loc.Y = FMath::Clamp(Loc.Y + Axis.Y * PanSpeed * DeltaSeconds, -PanLimit.Y, PanLimit.Y);
	SetActorLocation(Loc);
}

void ASFCameraPawn::ZoomCamera(float Delta)
{
	ArmLength = FMath::Clamp(ArmLength - Delta * ZoomStep, MinArmLength, MaxArmLength);
	if (SpringArm)
	{
		SpringArm->TargetArmLength = ArmLength;
	}
}
