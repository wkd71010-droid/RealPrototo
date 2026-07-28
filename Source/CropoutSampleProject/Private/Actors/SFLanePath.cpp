// Copyright StrikeForge Project. All Rights Reserved.

#include "Actors/SFLanePath.h"
#include "Components/SplineComponent.h"

ASFLanePath::ASFLanePath()
{
	PrimaryActorTick.bCanEverTick = false;

	Spline = CreateDefaultSubobject<USplineComponent>(TEXT("Spline"));
	SetRootComponent(Spline);
}

FVector ASFLanePath::GetPointAtAlpha(float Alpha) const
{
	if (!Spline)
	{
		return GetActorLocation();
	}

	const float Distance = Spline->GetSplineLength() * FMath::Clamp(Alpha, 0.f, 1.f);
	return Spline->GetLocationAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World);
}
