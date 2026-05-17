// Fill out your copyright notice in the Description page of Project Settings.


#include "Mortar.h"

#include "../UnrealCaseCharacter.h"
#include "InventoryComponent.h"
#include "MortarProjectile.h"
#include "MortarUI.h"

#include "Blueprint/UserWidget.h"
#include "Camera/CameraComponent.h"
#include "Camera/CameraShakeBase.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"

// Sets default values
AMortar::AMortar()
{
	// Event-driven rotation only — no per-frame work required.
	PrimaryActorTick.bCanEverTick = false;

	MortarRoot = CreateDefaultSubobject<USceneComponent>(TEXT("MortarRoot"));
	RootComponent = MortarRoot;

	InteractionVolume = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionVolume"));
	InteractionVolume->SetupAttachment(RootComponent);
	InteractionVolume->InitSphereRadius(180.f);
	InteractionVolume->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	InteractionVolume->SetGenerateOverlapEvents(true);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(RootComponent);
	Camera->SetRelativeLocation(FVector(-220.f, 0.f, 160.f));
	Camera->SetRelativeRotation(FRotator(-15.f, 0.f, 0.f));

	BarrelPivot = CreateDefaultSubobject<USceneComponent>(TEXT("BarrelPivot"));
	BarrelPivot->SetupAttachment(RootComponent);

	Muzzle = CreateDefaultSubobject<USceneComponent>(TEXT("Muzzle"));
	Muzzle->SetupAttachment(BarrelPivot);

	LandingSphereComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LandingSphereComp"));
	LandingSphereComp->SetupAttachment(RootComponent);
	LandingSphereComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	LandingSphereComp->SetCastShadow(false);
	LandingSphereComp->SetVisibility(false);
}

// Called when the game starts or when spawned
void AMortar::BeginPlay()
{
	Super::BeginPlay();

	InteractionVolume->OnComponentBeginOverlap.AddDynamic(this, &AMortar::OnInteractionBeginOverlap);
	InteractionVolume->OnComponentEndOverlap.AddDynamic(this, &AMortar::OnInteractionEndOverlap);

	// Snap the barrel to the starting pitch so the mesh is never at 0° on first frame.
	SetBarrelPitch(CurrentPitchDeg);

	// Sync camera to the editable default (BP subclass may have overridden CameraDefaultOffset/Rotation).
	if (Camera)
	{
		Camera->SetRelativeLocation(CameraDefaultOffset);
		Camera->SetRelativeRotation(CameraDefaultRotation);
	}
	
	ClearTrajectoryPreview();
}

void AMortar::SetBarrelPitch(float PitchDeg)
{
	CurrentPitchDeg = FMath::Clamp(PitchDeg, MinPitchDeg, MaxPitchDeg);

	// FRotator(Pitch, Yaw, Roll): positive Pitch tilts the nose UP in UE coordinates.
	// We negate so that a higher angle means the barrel points more skyward.
	// Adjust sign here if the barrel pivots the wrong way with your model's orientation.
	const FRotator BarrelRot(CurrentPitchDeg, 0.f, 0.f);
	if (BarrelPivot)
	{
		BarrelPivot->SetRelativeRotation(BarrelRot);
	}

	UpdateTrajectoryPreview();
}

void AMortar::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (APlayerController* PC = Cast<APlayerController>(NewController))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (MortarMappingContext)
			{
				Subsystem->AddMappingContext(MortarMappingContext, 1);
			}
		}

		PC->SetViewTargetWithBlend(this, ViewBlendTime);
		if (PreviousCharacter)
		{
			PreviousCharacter->GetMesh()->SetVisibility(false);
		}

		if (MortarHUDClass)
		{
			MortarHUD = CreateWidget<UMortarUI>(PC, MortarHUDClass);
			if (MortarHUD)
			{
				MortarHUD->AddToViewport();
				MortarHUD->BindToMortar(this);
			}
		}

		PC->bShowMouseCursor = true;
		FInputModeGameAndUI InputMode;
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		InputMode.SetHideCursorDuringCapture(false);
		PC->SetInputMode(InputMode);
	}

	UpdateTrajectoryPreview();
}

void AMortar::UnPossessed()
{
	if (PreviousCharacter)
	{
		PreviousCharacter->GetMesh()->SetVisibility(true);
	}

	ClearTrajectoryPreview();

	if (MortarHUD)
	{
		MortarHUD->Unbind();
		MortarHUD->RemoveFromParent();
		MortarHUD = nullptr;
	}

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (MortarMappingContext)
			{
				Subsystem->RemoveMappingContext(MortarMappingContext);
			}
		}

		PC->bShowMouseCursor = false;
		PC->SetInputMode(FInputModeGameOnly());
	}

	Super::UnPossessed();
}

void AMortar::RequestPossession(AUnrealCaseCharacter* Character)
{
	if (!Character)
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(Character->GetController());
	if (!PC)
	{
		return;
	}

	PreviousCharacter = Character;
	PC->Possess(this);
}

void AMortar::Interact(const FInputActionValue& Value)
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC || !PreviousCharacter)
	{
		return;
	}

	AUnrealCaseCharacter* CharacterToRestore = PreviousCharacter;
	CharacterToRestore->GetMesh()->SetVisibility(true);
	PreviousCharacter = nullptr;

	PC->Possess(CharacterToRestore);
	PC->SetViewTargetWithBlend(CharacterToRestore, ViewBlendTime);
}

UInventoryComponent* AMortar::GetOperatorInventory() const
{
	return PreviousCharacter ? PreviousCharacter->GetInventory() : nullptr;
}

bool AMortar::Fire(EAmmoType Type, float InitialSpeed, float PitchDeg)
{
	UInventoryComponent* Inventory = GetOperatorInventory();
	if (!Inventory || Inventory->GetCountOfType(Type) <= 0)
	{
		return false;
	}

	const TSubclassOf<AMortarProjectile>* ProjectileClassPtr = ProjectileByType.Find(Type);
	if (!ProjectileClassPtr || !**ProjectileClassPtr)
	{
		return false;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	SetBarrelPitch(PitchDeg);
	const float YawDeg = GetActorRotation().Yaw;
	const FRotator SpawnRotation(CurrentPitchDeg, YawDeg, 0.f);
	const FVector SpawnLocation = Muzzle ? Muzzle->GetComponentLocation() : GetActorLocation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = GetInstigator();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AMortarProjectile* Projectile = World->SpawnActor<AMortarProjectile>(*ProjectileClassPtr, SpawnLocation, SpawnRotation, SpawnParams);
	if (!Projectile)
	{
		return false;
	}

	Projectile->Launch(InitialSpeed);
	Inventory->ConsumeOne(Type);

	const FVector MuzzleLocation = SpawnLocation;

	if (MuzzleFlashFX)
	{
		UGameplayStatics::SpawnEmitterAtLocation(World, MuzzleFlashFX, MuzzleLocation, SpawnRotation);
	}

	if (FireSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, FireSound, MuzzleLocation);
	}

	if (FireCameraShake)
	{
		FAmmoTypeDef Def;
		float ShakeScale = 1.f;
		if (Inventory->GetTypeDef(Type, Def))
		{
			// Linearly map weight 5–15 kg to shake scale 0.5–1.5.
			ShakeScale = FMath::GetMappedRangeValueClamped(FVector2D(5.f, 15.f), FVector2D(0.5f, 1.5f), Def.Weight);
		}
		APlayerController* PC = Cast<APlayerController>(GetController());
		if (PC)
		{
			PC->ClientStartCameraShake(FireCameraShake, ShakeScale);
		}
	}

	return true;
}

void AMortar::SetPreviewSpeed(float SpeedCmS)
{
	CurrentPreviewSpeed = FMath::Clamp(SpeedCmS, MinInitialSpeed, MaxInitialSpeed);
	UpdateTrajectoryPreview();
}

void AMortar::OnInteractionBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (AUnrealCaseCharacter* Character = Cast<AUnrealCaseCharacter>(OtherActor))
	{
		Character->SetNearbyMortar(this);
	}
}

void AMortar::OnInteractionEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (AUnrealCaseCharacter* Character = Cast<AUnrealCaseCharacter>(OtherActor))
	{
		// Only clear if we're still the registered mortar — guards against rapid overlap reorder.
		if (Character->GetNearbyMortar() == this)
		{
			Character->SetNearbyMortar(nullptr);
		}
	}
}

// Called to bind functionality to input
void AMortar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (RotateAction)
		{
			EnhancedInput->BindAction(RotateAction, ETriggerEvent::Triggered, this, &AMortar::Rotate);
		}
		if (InteractAction)
		{
			EnhancedInput->BindAction(InteractAction, ETriggerEvent::Started, this, &AMortar::Interact);
		}
	}
}

void AMortar::Rotate(const FInputActionValue& Value)
{
	const float AxisValue = Value.Get<float>();
	if (FMath::IsNearlyZero(AxisValue))
	{
		return;
	}

	const float DeltaYaw = AxisValue * YawSpeed * GetWorld()->GetDeltaSeconds();
	AddActorLocalRotation(FRotator(0.f, DeltaYaw, 0.f));
	UpdateTrajectoryPreview();
}

void AMortar::UpdateTrajectoryPreview()
{
	if (!bShowTrajectoryPreview || !Muzzle || !GetController())
	{
		return;
	}

	const FVector StartLocation = Muzzle->GetComponentLocation();
	const FRotator LaunchRotation(CurrentPitchDeg, GetActorRotation().Yaw, 0.f);
	const FVector LaunchVelocity = LaunchRotation.Vector() * CurrentPreviewSpeed;

	FPredictProjectilePathParams Params;
	Params.StartLocation = StartLocation;
	Params.LaunchVelocity = LaunchVelocity;
	Params.bTraceWithCollision = true;
	Params.ProjectileRadius = 0.f;
	Params.MaxSimTime = TrajectorySimTime;
	Params.SimFrequency = TrajectorySimFrequency;
	Params.DrawDebugType = EDrawDebugTrace::None;
	Params.bTraceWithChannel = true;
	Params.TraceChannel = ECC_WorldStatic;
	Params.ActorsToIgnore.Add(this);
	if (PreviousCharacter)
	{
		Params.ActorsToIgnore.Add(PreviousCharacter);
	}

	FPredictProjectilePathResult Result;
	UGameplayStatics::PredictProjectilePath(this, Params, Result);

	const TArray<FPredictProjectilePathPointData>& Path = Result.PathData;

	if (Path.Num() > 0)
	{
		const FVector LandingPoint = Path.Last().Location;

		if (LandingSphereComp)
		{
			if (LandingSphereMeshAsset) LandingSphereComp->SetStaticMesh(LandingSphereMeshAsset);
			if (LandingSphereMaterial)  LandingSphereComp->SetMaterial(0, LandingSphereMaterial);
			LandingSphereComp->SetWorldLocation(LandingPoint);
			// Engine sphere mesh has a 50 cm natural radius; scale to match LandingSphereRadius.
			const float SphereScale = LandingSphereRadius / 50.f;
			LandingSphereComp->SetWorldScale3D(FVector(SphereScale));
			LandingSphereComp->SetVisibility(true);
		}

		const float HorizDist = (LandingPoint - GetActorLocation()).Size2D();
		const float Range = FMath::Max(TrajectoryFarDistanceCm - TrajectoryNearDistanceCm, 1.f);
		const float Alpha = FMath::Clamp((HorizDist - TrajectoryNearDistanceCm) / Range, 0.f, 1.f);

		if (Camera)
		{
			Camera->SetRelativeLocation(FMath::Lerp(CameraDefaultOffset, CameraFarOffset, Alpha));
			Camera->SetRelativeRotation(FRotator(
				FMath::Lerp(CameraDefaultRotation.Pitch, CameraFarRotation.Pitch, Alpha),
				FMath::Lerp(CameraDefaultRotation.Yaw,   CameraFarRotation.Yaw,   Alpha),
				FMath::Lerp(CameraDefaultRotation.Roll,  CameraFarRotation.Roll,  Alpha)));
		}
	}
	else if (LandingSphereComp)
	{
		LandingSphereComp->SetVisibility(false);
	}
}

void AMortar::ClearTrajectoryPreview()
{
	if (LandingSphereComp) LandingSphereComp->SetVisibility(false);

	if (Camera)
	{
		Camera->SetRelativeLocation(CameraDefaultOffset);
		Camera->SetRelativeRotation(CameraDefaultRotation);
	}
}

void AMortar::PostInitializeComponents()
{
    Super::PostInitializeComponents();

    // The serialized placed-actor instance may not have the C++ pointer resolved
    // (name mismatch from component renames, or stale level data). Recover by class.
    if (!Camera)
    {
        Camera = FindComponentByClass<UCameraComponent>();
    }
}
