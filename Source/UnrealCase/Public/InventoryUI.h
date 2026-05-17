// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryUI.generated.h"

class UInventoryComponent;
class UTextBlock;
class UWrapBox;
class UProgressBar;
class UInventorySlotWidget;

UCLASS()
class UNREALCASE_API UInventoryUI : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Bind this widget to an inventory and do an initial refresh. */
	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	void BindToInventory(UInventoryComponent* InventoryComp);

	/** Unbind the inventory delegate and clear the cached pointer. Safe to call multiple times. */
	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	void Unbind();

protected:
	virtual void NativeDestruct() override;

	/** Shows "X.X / 40 kg". */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WeightLabel;

	/** Wrap-box grid populated with one UInventorySlotWidget per slot. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> SlotContainer;

	/** Fills 0→1 as current weight approaches capacity. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> WeightBar;

	/** Blueprint subclass (WBP_InventorySlot) used to instantiate each grid cell. Set in WBP_Inventory Class Defaults. */
	UPROPERTY(EditDefaultsOnly, Category = "Inventory UI")
	TSubclassOf<UInventorySlotWidget> SlotWidgetClass;

private:
	UFUNCTION()
	void HandleInventoryChanged();

	void RefreshAll();
	void RefreshWeight();
	void RefreshSlots();

	TWeakObjectPtr<UInventoryComponent> BoundInventory;
};
