// Fill out your copyright notice in the Description page of Project Settings.

#include "InventorySlotWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"

void UInventorySlotWidget::SetSlotData(const FAmmoSlot& AmmoSlot, const FAmmoTypeDef& Def)
{
	if (SlotImage)
	{
		if (Def.Icon)
		{
			SlotImage->SetBrushFromTexture(Def.Icon);
		}
		const FLinearColor Tint = (AmmoSlot.Quantity > 0)
			? FLinearColor::White
			: FLinearColor(0.3f, 0.3f, 0.3f, 1.f);
		SlotImage->SetColorAndOpacity(Tint);
	}

	if (TextBlock_Count)
	{
		if (AmmoSlot.Quantity > 1)
		{
			TextBlock_Count->SetText(FText::FromString(
				FString::Printf(TEXT("x%d"), AmmoSlot.Quantity)
			));
			TextBlock_Count->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
		else
		{
			TextBlock_Count->SetVisibility(ESlateVisibility::Collapsed);
		}
	}

	if (TextBlock_Weight)
	{
		TextBlock_Weight->SetText(FText::FromString(
			FString::Printf(TEXT("%.0f kg"), Def.Weight * AmmoSlot.Quantity)
		));
	}
}
