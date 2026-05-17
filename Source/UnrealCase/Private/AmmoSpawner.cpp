// Fill out your copyright notice in the Description page of Project Settings.


#include "AmmoSpawner.h"

#include "AmmoPickup.h"
#include "Engine/World.h"

AAmmoSpawner::AAmmoSpawner()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AAmmoSpawner::BeginPlay()
{
	Super::BeginPlay();

	if (PickupClasses.Num() == 0)
	{
		return;
	}

	for (int32 i = 0; i < SpawnCount; ++i)
	{
		SpawnOne();
	}
}

void AAmmoSpawner::SpawnOne()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	// Pick a random valid pickup class.
	const int32 ClassIdx = FMath::RandRange(0, PickupClasses.Num() - 1);
	const TSubclassOf<AAmmoPickup> PickupClass = PickupClasses[ClassIdx];
	if (!*PickupClass)
	{
		return;
	}

	// Random XY in a disc around the spawner.
	const FVector2D Offset2D = FMath::RandPointInCircle(SpawnRadius);
	const FVector Center = GetActorLocation();
	const FVector TraceStart = Center + FVector(Offset2D.X, Offset2D.Y, TraceHeightUp);
	const FVector TraceEnd = TraceStart + FVector(0.f, 0.f, -TraceDistanceDown);

	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(AmmoSpawnerGround), true, this);

	FVector SpawnLocation;
	if (World->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_WorldStatic, Params))
	{
		SpawnLocation = Hit.ImpactPoint + FVector(0.f, 0.f, GroundOffset);
	}
	else
	{
		// No ground under this XY — drop at the spawner's height as a fallback.
		SpawnLocation = FVector(TraceStart.X, TraceStart.Y, Center.Z + GroundOffset);
	}

	const FRotator SpawnRotation(0.f, FMath::FRandRange(0.f, 360.f), 0.f);

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	SpawnParams.Owner = this;

	World->SpawnActor<AAmmoPickup>(PickupClass, SpawnLocation, SpawnRotation, SpawnParams);
}
