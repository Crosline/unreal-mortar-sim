// Fill out your copyright notice in the Description page of Project Settings.


#include "MortarProjectile.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"

AMortarProjectile::AMortarProjectile()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	RootComponent = CollisionSphere;
	CollisionSphere->InitSphereRadius(8.f);
	CollisionSphere->SetCollisionProfileName(TEXT("Projectile"));
	CollisionSphere->SetNotifyRigidBodyCollision(true);
	CollisionSphere->OnComponentHit.AddDynamic(this, &AMortarProjectile::OnProjectileHit);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = CollisionSphere;
	ProjectileMovement->InitialSpeed = 0.f;       // Velocity is applied explicitly in Launch().
	ProjectileMovement->MaxSpeed = 0.f;           // 0 = no cap; muzzle velocity is set by the operator.
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = false;
	ProjectileMovement->ProjectileGravityScale = 1.f;

	// Fallback cleanup if the round never collides with anything.
	InitialLifeSpan = 15.f;
}

void AMortarProjectile::Launch(float InitialSpeed)
{
	if (!ProjectileMovement)
	{
		return;
	}

	ProjectileMovement->Velocity = GetActorForwardVector() * InitialSpeed;
	ProjectileMovement->UpdateComponentVelocity();
}

void AMortarProjectile::OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		Destroy();
		return;
	}

	const FVector ImpactPoint = Hit.ImpactPoint;

	// Spawn FX and sound before Destroy() so they are detached from actor lifetime.
	if (ImpactFX)
	{
		UGameplayStatics::SpawnEmitterAtLocation(World, ImpactFX, ImpactPoint, Hit.ImpactNormal.Rotation(),
			FVector(ImpactFXScale), /*bAutoDestroy=*/true);
	}

	if (ImpactSound)
	{
		UGameplayStatics::PlaySoundAtLocation(World, ImpactSound, ImpactPoint);
	}

	// Push nearby simulating physics bodies radially outward from the impact point.
	if (ImpactImpulse > 0.f && ImpactRadius > 0.f)
	{
		TArray<FOverlapResult> Overlaps;
		World->OverlapMultiByChannel(Overlaps, ImpactPoint, FQuat::Identity, ECC_WorldDynamic, FCollisionShape::MakeSphere(ImpactRadius));
		for (const FOverlapResult& Result : Overlaps)
		{
			if (UPrimitiveComponent* Prim = Result.GetComponent())
			{
				if (Prim->IsSimulatingPhysics())
				{
					Prim->AddRadialImpulse(ImpactPoint, ImpactRadius, ImpactImpulse, RIF_Linear, /*bVelChange=*/false);
				}
			}
		}
	}

	Destroy();
}
