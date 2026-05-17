// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AmmoTypes.h"
#include "AmmoPickup.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UInventoryComponent;
class AUnrealCaseCharacter;

UCLASS()
class UNREALCASE_API AAmmoPickup : public AActor
{
	GENERATED_BODY()

public:
	AAmmoPickup();

	UFUNCTION(BlueprintPure, Category = "Pickup")
	EAmmoType GetAmmoType() const { return AmmoType; }

	/** Attempt to deposit this pickup's shell into the inventory. Destroys the actor on success. */
	UFUNCTION(BlueprintCallable, Category = "Pickup")
	bool TryPickUp(UInventoryComponent* Inventory);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* PickupVolume;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* Mesh;

	/** Ammo type granted on pickup. Set per BP subclass — base C++ has no opinion. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pickup")
	EAmmoType AmmoType = EAmmoType::Type1;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	float HoverAmplitude = 15.f;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	float HoverFrequency = 1.f;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	float RotationSpeed = 90.f;

private:
	float ElapsedTime = 0.f;
};
