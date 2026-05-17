// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AmmoSpawner.generated.h"

class AAmmoPickup;

UCLASS()
class UNREALCASE_API AAmmoSpawner : public AActor
{
	GENERATED_BODY()

public:
	AAmmoSpawner();

protected:
	virtual void BeginPlay() override;

	/** Pickup BP subclasses the spawner picks from at random (one entry per shell type). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner")
	TArray<TSubclassOf<AAmmoPickup>> PickupClasses;

	/** Total number of pickups to scatter on BeginPlay. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner", meta = (ClampMin = "0"))
	int32 SpawnCount = 12;

	/** Planar radius (cm) around the spawner used to randomize XY placement. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner", meta = (ClampMin = "0.0"))
	float SpawnRadius = 2000.f;

	/** Height (cm) above this actor's location at which the downward ground trace starts. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner", meta = (ClampMin = "0.0"))
	float TraceHeightUp = 1000.f;

	/** Distance (cm) traced downward looking for ground from the start point. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner", meta = (ClampMin = "0.0"))
	float TraceDistanceDown = 5000.f;

	/** Vertical offset added to the trace hit before spawning, so pickups don't z-fight the floor. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner")
	float GroundOffset = 10.f;

private:
	void SpawnOne();
};
