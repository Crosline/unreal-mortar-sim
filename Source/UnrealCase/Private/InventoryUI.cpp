// Fill out your copyright notice in the Description page of Project Settings.

#include "InventoryUI.h"
#include "InventoryComponent.h"
#include "InventorySlotWidget.h"
#include "AmmoTypes.h"
#include "Components/TextBlock.h"
#include "Components/WrapBox.h"
#include "Components/WrapBoxSlot.h"
#include "Components/ProgressBar.h"

void UInventoryUI::BindToInventory(UInventoryComponent* InventoryComp)
{
	Unbind();

	if (!InventoryComp)
	{
		return;
	}

	BoundInventory = InventoryComp;
	InventoryComp->OnInventoryChanged.AddDynamic(this, &UInventoryUI::HandleInventoryChanged);
	RefreshAll();
}

void UInventoryUI::Unbind()
{
	if (BoundInventory.IsValid())
	{
		BoundInventory->OnInventoryChanged.RemoveDynamic(this, &UInventoryUI::HandleInventoryChanged);
	}
	BoundInventory = nullptr;
}

void UInventoryUI::NativeDestruct()
{
	Unbind();
	Super::NativeDestruct();
}

void UInventoryUI::HandleInventoryChanged()
{
	RefreshAll();
}

void UInventoryUI::RefreshAll()
{
	RefreshWeight();
	RefreshSlots();
}

void UInventoryUI::RefreshWeight()
{
	if (!BoundInventory.IsValid())
	{
		return;
	}

	const float Current = BoundInventory->GetCurrentWeight();
	const float Capacity = BoundInventory->GetWeightCapacity();

	if (WeightLabel)
	{
		WeightLabel->SetText(FText::FromString(
			FString::Printf(TEXT("%.1f / %.0f kg"), Current, Capacity)
		));
	}

	if (WeightBar && Capacity > 0.f)
	{
		WeightBar->SetPercent(Current / Capacity);
	}
}

void UInventoryUI::RefreshSlots()
{
	if (!SlotContainer || !BoundInventory.IsValid() || !SlotWidgetClass)
	{
		return;
	}

	SlotContainer->ClearChildren();

	for (const FAmmoSlot& AmmoSlot : BoundInventory->GetSlots())
	{
		FAmmoTypeDef Def;
		if (!BoundInventory->GetTypeDef(AmmoSlot.Type, Def))
		{
			continue;
		}

		UInventorySlotWidget* SlotWidget = CreateWidget<UInventorySlotWidget>(this, SlotWidgetClass);
		if (!SlotWidget)
		{
			continue;
		}

		SlotWidget->SetSlotData(AmmoSlot, Def);

		if (UWrapBoxSlot* WrapSlot = Cast<UWrapBoxSlot>(SlotContainer->AddChild(SlotWidget)))
		{
			WrapSlot->SetPadding(FMargin(4.f));
		}
	}
}
