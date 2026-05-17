// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "UnrealCaseCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UInventoryComponent;
class UInventoryUI;
class AMortar;
class AAmmoPickup;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class AUnrealCaseCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	/** Ammo inventory carried by this character. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Inventory, meta = (AllowPrivateAccess = "true"))
	UInventoryComponent* Inventory;

	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

	/** Interact Input Action (E) — possesses a nearby mortar. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* InteractAction;

	/** Pickup Input Action (F) — picks up a nearby ammo shell. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* PickupAction;

	/** Toggle Inventory Input Action (I) — shows/hides inventory widget in character mode only. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* ToggleInventoryAction;

	/** Widget class to instantiate for the inventory HUD. Set in the character Blueprint. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = UI, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UInventoryUI> InventoryUIClass;

	/** Live inventory widget instance; null when hidden. */
	UPROPERTY(Transient, BlueprintReadOnly, Category = UI, meta = (AllowPrivateAccess = "true"))
	UInventoryUI* InventoryWidget;

	/** Mortar the character is currently overlapping, if any. Set by AMortar's proximity volume. */
	UPROPERTY(Transient, BlueprintReadOnly, Category = Interaction, meta = (AllowPrivateAccess = "true"))
	AMortar* NearbyMortar;

	/** Ammo pickup currently overlapping the character, if any. Set by AAmmoPickup's volume. */
	UPROPERTY(Transient, BlueprintReadOnly, Category = Interaction, meta = (AllowPrivateAccess = "true"))
	AAmmoPickup* NearbyPickup;

public:
	AUnrealCaseCharacter();

	/** Called by AMortar's proximity volume on overlap begin/end. */
	void SetNearbyMortar(AMortar* Mortar) { NearbyMortar = Mortar; }
	AMortar* GetNearbyMortar() const { return NearbyMortar; }

	/** Called by AAmmoPickup's proximity volume on overlap begin/end. */
	void SetNearbyPickup(AAmmoPickup* Pickup) { NearbyPickup = Pickup; }
	AAmmoPickup* GetNearbyPickup() const { return NearbyPickup; }

protected:
	virtual void UnPossessed() override;

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	/** Called for E interact input — possesses NearbyMortar if set. */
	void Interact(const FInputActionValue& Value);

	/** Called for F pickup input — picks up NearbyPickup into the inventory if set. */
	void Pickup(const FInputActionValue& Value);

	/** Called for I input — toggles the inventory widget; blocked while possessing the mortar. */
	void ToggleInventory(const FInputActionValue& Value);

protected:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay();

public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
	/** Returns Inventory subobject **/
	FORCEINLINE UInventoryComponent* GetInventory() const { return Inventory; }
};

