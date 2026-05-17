// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AmmoTypes.h"
#include "InventoryComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UNREALCASE_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryComponent();

	/** Try to add a single shell of the given type. Fails if the type is unknown or would exceed capacity. */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool TryAddAmmo(EAmmoType Type);

	/** Remove one shell of the given type. Returns false if none in stock. */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool ConsumeOne(EAmmoType Type);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	float GetCurrentWeight() const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	float GetWeightCapacity() const { return WeightCapacity; }

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 GetCountOfType(EAmmoType Type) const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	const TArray<FAmmoSlot>& GetSlots() const { return Slots; }

	/** True iff adding one shell of Type would stay within WeightCapacity. */
	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool CanAdd(EAmmoType Type) const;

	/** Returns the type definition for a given ammo type. Returns false if the type is not configured. */
	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool GetTypeDef(EAmmoType Type, FAmmoTypeDef& OutDef) const;

	/** Fires whenever Slots changes (add, consume, slot removal). UI binds to this for refresh. */
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryChanged OnInventoryChanged;

protected:
	/** Maximum total carried weight (kg). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory", meta = (ClampMin = "0.0"))
	float WeightCapacity = 40.f;

	/** DataTable (row struct: FAmmoTypeDef) that defines weight, stackability, and icon per ammo type.
	 *  Row names must match EAmmoType value names: Type1, Type2, Type3. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<UDataTable> AmmoDataTable;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<FAmmoSlot> Slots;

private:
	const FAmmoTypeDef* FindDef(EAmmoType Type) const;
};
