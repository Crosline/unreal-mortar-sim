// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AmmoTypes.h"
#include "InventorySlotWidget.generated.h"

class UImage;
class UTextBlock;

UCLASS()
class UNREALCASE_API UInventorySlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Populate all child widgets from a live inventory slot and its type definition. */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SetSlotData(const FAmmoSlot& AmmoSlot, const FAmmoTypeDef& Def);

protected:
	/** Ammo icon. Set brush from Def.Icon; grey tint when Quantity == 0. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> SlotImage;

	/** Stack count label shown top-left, e.g. "x5". Collapsed when Quantity <= 1. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextBlock_Count;

	/** Total weight of this slot shown bottom-right, e.g. "5 kg". */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextBlock_Weight;
};
