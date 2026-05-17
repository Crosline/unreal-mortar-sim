// Fill out your copyright notice in the Description page of Project Settings.

#include "MortarUI.h"

#include "Mortar.h"
#include "InventoryComponent.h"

#include "Components/Button.h"
#include "Components/ComboBoxString.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"

namespace
{
	constexpr EAmmoType AmmoTypeOrder[] = { EAmmoType::Type1, EAmmoType::Type2, EAmmoType::Type3 };
}

void UMortarUI::NativeConstruct()
{
	Super::NativeConstruct();

	if (AmmoTypeCombo)
	{
		AmmoTypeCombo->OnSelectionChanged.AddDynamic(this, &UMortarUI::HandleAmmoSelectionChanged);
	}
	if (SpeedSlider)
	{
		SpeedSlider->OnValueChanged.AddDynamic(this, &UMortarUI::HandleSpeedChanged);
	}
	if (PitchSlider)
	{
		PitchSlider->OnValueChanged.AddDynamic(this, &UMortarUI::HandlePitchChanged);
	}
	if (FireButton)
	{
		FireButton->OnClicked.AddDynamic(this, &UMortarUI::HandleFireClicked);
	}
}

void UMortarUI::NativeDestruct()
{
	Unbind();
	Super::NativeDestruct();
}

void UMortarUI::BindToMortar(AMortar* Mortar)
{
	Unbind();

	if (!Mortar)
	{
		return;
	}

	BoundMortar = Mortar;
	BoundInventory = Mortar->GetOperatorInventory();

	if (UInventoryComponent* Inv = BoundInventory.Get())
	{
		Inv->OnInventoryChanged.AddDynamic(this, &UMortarUI::HandleInventoryChanged);
	}

	SelectedType = AmmoTypeOrder[0];

	const float InitialSpeedCmS = Mortar->GetPreviewSpeed();
	if (SpeedSlider)
	{
		SpeedSlider->SetMinValue(0.f);
		SpeedSlider->SetMaxValue(1.f);
		SpeedSlider->SetValue(NormalizeSpeed(InitialSpeedCmS));
	}
	const float InitialPitchDeg = Mortar->GetCurrentPitchDeg();
	if (PitchSlider)
	{
		PitchSlider->SetMinValue(0.f);
		PitchSlider->SetMaxValue(1.f);
		PitchSlider->SetValue(NormalizePitch(InitialPitchDeg));
	}

	if (SpeedValueLabel)
	{
		SpeedValueLabel->SetText(FText::FromString(FString::Printf(TEXT("%d m/s"), FMath::RoundToInt(InitialSpeedCmS / 100.f))));
	}
	Mortar->SetPreviewSpeed(InitialSpeedCmS);

	if (PitchValueLabel)
	{
		PitchValueLabel->SetText(FText::FromString(FString::Printf(TEXT("%d°"), FMath::RoundToInt(InitialPitchDeg))));
	}

	RefreshAll();
}

void UMortarUI::Unbind()
{
	if (UInventoryComponent* Inv = BoundInventory.Get())
	{
		Inv->OnInventoryChanged.RemoveDynamic(this, &UMortarUI::HandleInventoryChanged);
	}
	BoundMortar = nullptr;
	BoundInventory = nullptr;
}

void UMortarUI::HandleAmmoSelectionChanged(FString SelectedItem, ESelectInfo::Type /*SelectionType*/)
{
	EAmmoType Resolved;
	if (ResolveTypeFromLabel(SelectedItem, Resolved))
	{
		SelectedType = Resolved;
	}
	RefreshStockLabel();
	RefreshFireEnabled();
}

void UMortarUI::HandleSpeedChanged(float Value)
{
	const float Speed = RemapSpeed(Value);
	if (SpeedValueLabel)
	{
		SpeedValueLabel->SetText(FText::FromString(FString::Printf(TEXT("%d m/s"), FMath::RoundToInt(Speed / 100.f))));
	}
	if (AMortar* Mortar = BoundMortar.Get())
	{
		Mortar->SetPreviewSpeed(Speed);
	}
}

void UMortarUI::HandlePitchChanged(float Value)
{
	const float PitchDeg = RemapPitch(Value);

	if (PitchValueLabel)
	{
		PitchValueLabel->SetText(FText::FromString(FString::Printf(TEXT("%d°"), FMath::RoundToInt(PitchDeg))));
	}

	if (AMortar* Mortar = BoundMortar.Get())
	{
		Mortar->SetBarrelPitch(PitchDeg);
	}
}

void UMortarUI::HandleFireClicked()
{
	AMortar* Mortar = BoundMortar.Get();
	if (!Mortar || !SpeedSlider || !PitchSlider)
	{
		return;
	}

	const float Speed = RemapSpeed(SpeedSlider->GetValue());
	const float Pitch = RemapPitch(PitchSlider->GetValue());
	Mortar->Fire(SelectedType, Speed, Pitch);
}

void UMortarUI::HandleInventoryChanged()
{
	RefreshAll();
}

void UMortarUI::RefreshAll()
{
	RefreshComboLabels();
	RefreshStockLabel();
	RefreshFireEnabled();
}

void UMortarUI::RefreshComboLabels()
{
	if (!AmmoTypeCombo)
	{
		return;
	}

	AmmoTypeCombo->ClearOptions();
	int32 SelectedIndex = 0;
	for (int32 i = 0; i < UE_ARRAY_COUNT(AmmoTypeOrder); ++i)
	{
		const EAmmoType Type = AmmoTypeOrder[i];
		AmmoTypeCombo->AddOption(BuildComboItemLabel(Type));
		if (Type == SelectedType)
		{
			SelectedIndex = i;
		}
	}
	AmmoTypeCombo->SetSelectedIndex(SelectedIndex);
}

void UMortarUI::RefreshStockLabel()
{
	if (!StockLabel)
	{
		return;
	}
	const int32 Count = BoundInventory.IsValid() ? BoundInventory->GetCountOfType(SelectedType) : 0;
	const FText StockText = FText::Format(FText::FromString(TEXT("x{0}")), Count);
	StockLabel->SetText(StockText);
}

void UMortarUI::RefreshFireEnabled()
{
	if (!FireButton)
	{
		return;
	}
	const bool bHasStock = BoundInventory.IsValid() && BoundInventory->GetCountOfType(SelectedType) > 0;
	FireButton->SetIsEnabled(bHasStock);
}

float UMortarUI::RemapSpeed(float Normalized) const
{
	const AMortar* Mortar = BoundMortar.Get();
	if (!Mortar)
	{
		return 0.f;
	}
	return FMath::Lerp(Mortar->GetMinInitialSpeed(), Mortar->GetMaxInitialSpeed(), FMath::Clamp(Normalized, 0.f, 1.f));
}

float UMortarUI::RemapPitch(float Normalized) const
{
	const AMortar* Mortar = BoundMortar.Get();
	if (!Mortar)
	{
		return 0.f;
	}
	return FMath::Lerp(Mortar->GetMinPitchDeg(), Mortar->GetMaxPitchDeg(), FMath::Clamp(Normalized, 0.f, 1.f));
}

float UMortarUI::NormalizeSpeed(float SpeedCmS) const
{
	const AMortar* Mortar = BoundMortar.Get();
	if (!Mortar)
	{
		return 0.f;
	}
	const float Range = Mortar->GetMaxInitialSpeed() - Mortar->GetMinInitialSpeed();
	return FMath::IsNearlyZero(Range) ? 0.f : FMath::Clamp((SpeedCmS - Mortar->GetMinInitialSpeed()) / Range, 0.f, 1.f);
}

float UMortarUI::NormalizePitch(float PitchDeg) const
{
	const AMortar* Mortar = BoundMortar.Get();
	if (!Mortar)
	{
		return 0.f;
	}
	const float Range = Mortar->GetMaxPitchDeg() - Mortar->GetMinPitchDeg();
	return FMath::IsNearlyZero(Range) ? 0.f : FMath::Clamp((PitchDeg - Mortar->GetMinPitchDeg()) / Range, 0.f, 1.f);
}

FString UMortarUI::BuildComboItemLabel(EAmmoType Type) const
{
	const UEnum* Enum = StaticEnum<EAmmoType>();
	return Enum ? Enum->GetDisplayNameTextByValue(static_cast<int64>(Type)).ToString() : FString(TEXT("Ammo"));
}

bool UMortarUI::ResolveTypeFromLabel(const FString& Label, EAmmoType& OutType) const
{
	for (const EAmmoType Type : AmmoTypeOrder)
	{
		if (Label == BuildComboItemLabel(Type))
		{
			OutType = Type;
			return true;
		}
	}
	return false;
}
