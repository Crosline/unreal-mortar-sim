// Fill out your copyright notice in the Description page of Project Settings.


#include "AmmoPickup.h"

#include "InventoryComponent.h"
#include "../UnrealCaseCharacter.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"

AAmmoPickup::AAmmoPickup()
{
	PrimaryActorTick.bCanEverTick = true;

	PickupVolume = CreateDefaultSubobject<USphereComponent>(TEXT("PickupVolume"));
	RootComponent = PickupVolume;
	PickupVolume->InitSphereRadius(120.f);
	PickupVolume->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	PickupVolume->SetGenerateOverlapEvents(true);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AAmmoPickup::BeginPlay()
{
	Super::BeginPlay();

	PickupVolume->OnComponentBeginOverlap.AddDynamic(this, &AAmmoPickup::OnBeginOverlap);
	PickupVolume->OnComponentEndOverlap.AddDynamic(this, &AAmmoPickup::OnEndOverlap);
}

void AAmmoPickup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ElapsedTime += DeltaTime;

	const float Z = FMath::Sin(ElapsedTime * HoverFrequency * TWO_PI) * HoverAmplitude;
	Mesh->SetRelativeLocation(FVector(0.f, 0.f, Z));

	Mesh->AddLocalRotation(FRotator(0.f, RotationSpeed * DeltaTime, 0.f));
}

bool AAmmoPickup::TryPickUp(UInventoryComponent* Inventory)
{
	if (!Inventory)
	{
		return false;
	}

	if (!Inventory->TryAddAmmo(AmmoType))
	{
		return false;
	}

	Destroy();
	return true;
}

void AAmmoPickup::OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (AUnrealCaseCharacter* Character = Cast<AUnrealCaseCharacter>(OtherActor))
	{
		Character->SetNearbyPickup(this);
	}
}

void AAmmoPickup::OnEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (AUnrealCaseCharacter* Character = Cast<AUnrealCaseCharacter>(OtherActor))
	{
		if (Character->GetNearbyPickup() == this)
		{
			Character->SetNearbyPickup(nullptr);
		}
	}
}
