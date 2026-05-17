// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MortarProjectile.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;
class UParticleSystem;
class USoundBase;

UCLASS()
class UNREALCASE_API AMortarProjectile : public AActor
{
	GENERATED_BODY()

public:
	AMortarProjectile();

	/**
	 * Apply the requested initial speed along this actor's forward vector.
	 * The caller is responsible for setting the spawn rotation (mortar yaw + UI pitch);
	 * gravity then produces the parabolic arc via UProjectileMovementComponent.
	 */
	UFUNCTION(BlueprintCallable, Category = "Projectile")
	void Launch(float InitialSpeed);

protected:
	UFUNCTION()
	void OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* CollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UProjectileMovementComponent* ProjectileMovement;

	/** Cascade particle system spawned at impact. Set per BP_Projectile_* to vary by shell type. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FX")
	UParticleSystem* ImpactFX;

	/** Sound played at impact point. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FX")
	USoundBase* ImpactSound;

	/** Uniform scale applied to the spawned Niagara system. Set larger for heavier shells (e.g. 0.8 / 1.2 / 1.8). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FX", meta = (ClampMin = "0.1"))
	float ImpactFXScale = 1.f;

	/** Peak impulse (N·s) applied to physics bodies within ImpactRadius. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FX", meta = (ClampMin = "0.0"))
	float ImpactImpulse = 50000.f;

	/** Radius (cm) within which physics bodies receive the radial impulse. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FX", meta = (ClampMin = "0.0"))
	float ImpactRadius = 300.f;
};
