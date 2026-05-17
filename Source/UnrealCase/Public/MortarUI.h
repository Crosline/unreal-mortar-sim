// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Types/SlateEnums.h"
#include "AmmoTypes.h"
#include "MortarUI.generated.h"

class AMortar;
class UInventoryComponent;
class UComboBoxString;
class USlider;
class UTextBlock;
class UButton;

UCLASS()
class UNREALCASE_API UMortarUI : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Cache the mortar + its operator inventory, populate the combo, bind OnInventoryChanged, and refresh. */
	UFUNCTION(BlueprintCallable, Category = "Mortar UI")
	void BindToMortar(AMortar* Mortar);

	/** Unbind the inventory delegate and clear cached pointers. Safe to call multiple times. */
	UFUNCTION(BlueprintCallable, Category = "Mortar UI")
	void Unbind();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UPROPERTY(meta = (BindWidget))
	UComboBoxString* AmmoTypeCombo;

	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* StockLabel;

	UPROPERTY(meta = (BindWidget))
	USlider* SpeedSlider;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* SpeedValueLabel;

	UPROPERTY(meta = (BindWidget))
	USlider* PitchSlider;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* PitchValueLabel;

	UPROPERTY(meta = (BindWidget))
	UButton* FireButton;

	/** Initial normalized position of PitchSlider on bind (0..1). */
	UPROPERTY(EditDefaultsOnly, Category = "Mortar UI", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float DefaultPitchNormalized = 0.5f;

	UFUNCTION()
	void HandleAmmoSelectionChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

	UFUNCTION()
	void HandleSpeedChanged(float Value);

	UFUNCTION()
	void HandlePitchChanged(float Value);

	UFUNCTION()
	void HandleFireClicked();

	UFUNCTION()
	void HandleInventoryChanged();

private:
	void RefreshAll();
	void RefreshComboLabels();
	void RefreshStockLabel();
	void RefreshFireEnabled();

	float RemapSpeed(float Normalized) const;
	float RemapPitch(float Normalized) const;
	float NormalizeSpeed(float SpeedCmS) const;
	float NormalizePitch(float PitchDeg) const;

	FString BuildComboItemLabel(EAmmoType Type) const;
	bool ResolveTypeFromLabel(const FString& Label, EAmmoType& OutType) const;

	TWeakObjectPtr<AMortar> BoundMortar;
	TWeakObjectPtr<UInventoryComponent> BoundInventory;
	EAmmoType SelectedType = EAmmoType::Type1;
};
