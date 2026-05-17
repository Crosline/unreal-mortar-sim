// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Camera/CameraShakeBase.h"
#include "AmmoTypes.h"
#include "Mortar.generated.h"

class UInputMappingContext;
class UInputAction;
class USphereComponent;
class UCameraComponent;
class USceneComponent;
class UStaticMeshComponent;
class UStaticMesh;
class UMaterialInterface;
class AUnrealCaseCharacter;
class AMortarProjectile;
class UInventoryComponent;
class UMortarUI;
class USoundBase;
class UParticleSystem;
struct FInputActionValue;

UCLASS()
class UNREALCASE_API AMortar : public APawn
{
	GENERATED_BODY()

public:
	AMortar();

	/** Called by a character that pressed Interact while standing in our InteractionVolume. */
	UFUNCTION(BlueprintCallable, Category = "Mortar")
	void RequestPossession(AUnrealCaseCharacter* Character);

	/**
	 * Fire one shell of the given type with the supplied muzzle velocity and pitch.
	 * Returns true if a projectile was spawned (inventory had stock and a projectile class is configured).
	 * The mortar's current Yaw + PitchDeg defines the launch direction; gravity produces the arc.
	 * UMortarUI is expected to clamp PitchDeg to [MinPitchDeg, MaxPitchDeg] — the mortar clamps defensively.
	 */
	UFUNCTION(BlueprintCallable, Category = "Mortar")
	bool Fire(EAmmoType Type, float InitialSpeed, float PitchDeg);

	/** Inventory of the character currently operating (or last operating) this mortar. Used by UMortarUI for ammo selection. */
	UFUNCTION(BlueprintPure, Category = "Mortar")
	UInventoryComponent* GetOperatorInventory() const;

	UFUNCTION(BlueprintPure, Category = "Mortar|Firing")
	float GetMinInitialSpeed() const { return MinInitialSpeed; }

	UFUNCTION(BlueprintPure, Category = "Mortar|Firing")
	float GetMaxInitialSpeed() const { return MaxInitialSpeed; }

	UFUNCTION(BlueprintPure, Category = "Mortar|Firing")
	float GetMinPitchDeg() const { return MinPitchDeg; }

	UFUNCTION(BlueprintPure, Category = "Mortar|Firing")
	float GetMaxPitchDeg() const { return MaxPitchDeg; }

	/** Set barrel elevation in degrees; updates the visual rotation. Call from UI on pitch slider change. */
	UFUNCTION(BlueprintCallable, Category = "Mortar")
	void SetBarrelPitch(float PitchDeg);

	UFUNCTION(BlueprintPure, Category = "Mortar|Firing")
	float GetCurrentPitchDeg() const { return CurrentPitchDeg; }

	/** Update the muzzle speed used to draw the live trajectory arc. Called by UMortarUI on speed slider change. */
	UFUNCTION(BlueprintCallable, Category = "Mortar|Trajectory")
	void SetPreviewSpeed(float SpeedCmS);

	UFUNCTION(BlueprintPure, Category = "Mortar|Trajectory")
	float GetPreviewSpeed() const { return CurrentPreviewSpeed; }

protected:
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;

	virtual void PossessedBy(AController* NewController) override;
	virtual void UnPossessed() override;

	/** Called for yaw rotation input (left/right arrow keys). */
	void Rotate(const FInputActionValue& Value);

	/** Called for Interact input — returns possession to the character. */
	void Interact(const FInputActionValue& Value);

	UFUNCTION()
	void OnInteractionBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnInteractionEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* MortarRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* InteractionVolume;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCameraComponent* Camera;

	/** Pivot at the barrel's elevation axis. Position in BP to match the physical trunnion on the model. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* BarrelPivot;

	/** Attach to barrel mesh in BP so it follows pitch. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* Muzzle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* LandingSphereComp;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* MortarMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* RotateAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* InteractAction;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mortar|Firing")
	float CurrentPitchDeg = 30.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mortar|Trajectory")
	float CurrentPreviewSpeed = 1000.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar", meta = (ClampMin = "0.0"))
	float YawSpeed = 45.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar", meta = (ClampMin = "0.0"))
	float ViewBlendTime = 0.35f;

	/** Minimum allowed pitch when firing, degrees above horizontal. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Firing", meta = (ClampMin = "0.0", ClampMax = "90.0"))
	float MinPitchDeg = 45.f;

	/** Maximum allowed pitch when firing, degrees above horizontal. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Firing", meta = (ClampMin = "0.0", ClampMax = "90.0"))
	float MaxPitchDeg = 90.f;

	/** Projectile class spawned for each ammo type. Assigned in the BP. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Firing")
	TMap<EAmmoType, TSubclassOf<AMortarProjectile>> ProjectileByType;

	/** Minimum allowed initial muzzle speed (cm/s). UMortarUI's speed slider remaps from 0..1 to this range. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Firing", meta = (ClampMin = "0.0"))
	float MinInitialSpeed = 1000.f;

	/** Maximum allowed initial muzzle speed (cm/s). UMortarUI's speed slider remaps from 0..1 to this range. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Firing", meta = (ClampMin = "0.0"))
	float MaxInitialSpeed = 5000.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|FX")
	USoundBase* FireSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|FX")
	TSubclassOf<UCameraShakeBase> FireCameraShake;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|FX")
	UParticleSystem* MuzzleFlashFX;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|UI")
	TSubclassOf<UMortarUI> MortarHUDClass;

	UPROPERTY(Transient)
	UMortarUI* MortarHUD;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Mortar")
	AUnrealCaseCharacter* PreviousCharacter;

	// ---- Trajectory preview ----

	/** Master toggle — allows designers to disable the preview in shipping. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Trajectory")
	bool bShowTrajectoryPreview = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Trajectory", meta = (ClampMin = "0.1"))
	float TrajectorySimTime = 10.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Trajectory", meta = (ClampMin = "1.0"))
	float TrajectorySimFrequency = 30.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Trajectory")
	UStaticMesh* LandingSphereMeshAsset;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Trajectory")
	UMaterialInterface* LandingSphereMaterial;

	/** Radius (cm); assumes the engine sphere mesh has a 50 cm natural radius. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Trajectory", meta = (ClampMin = "1.0"))
	float LandingSphereRadius = 80.f;

	// ---- Camera zoom based on landing distance ----

	/** Camera offset when landing point is close; zooms out as distance approaches TrajectoryFarDistanceCm. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Trajectory|Camera")
	FVector CameraDefaultOffset = FVector(-220.f, 0.f, 160.f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Trajectory|Camera")
	FRotator CameraDefaultRotation = FRotator(-15.f, 0.f, 0.f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Trajectory|Camera")
	FVector CameraFarOffset = FVector(-450.f, 0.f, 300.f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Trajectory|Camera")
	FRotator CameraFarRotation = FRotator(-40.f, 0.f, 0.f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Trajectory|Camera", meta = (ClampMin = "0.0"))
	float TrajectoryNearDistanceCm = 1000.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mortar|Trajectory|Camera", meta = (ClampMin = "0.0"))
	float TrajectoryFarDistanceCm = 8000.f;

private:
	void UpdateTrajectoryPreview();
	void ClearTrajectoryPreview();

public:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
