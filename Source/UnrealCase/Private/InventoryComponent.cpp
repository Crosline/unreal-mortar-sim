// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryComponent.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

const FAmmoTypeDef* UInventoryComponent::FindDef(EAmmoType Type) const
{
	if (!AmmoDataTable)
	{
		return nullptr;
	}
	const FString RowName = StaticEnum<EAmmoType>()->GetNameStringByValue(static_cast<int64>(Type));
	return AmmoDataTable->FindRow<FAmmoTypeDef>(FName(*RowName), TEXT("UInventoryComponent"));
}

float UInventoryComponent::GetCurrentWeight() const
{
	float Total = 0.f;
	for (const FAmmoSlot& Slot : Slots)
	{
		if (const FAmmoTypeDef* Def = FindDef(Slot.Type))
		{
			Total += Def->Weight * Slot.Quantity;
		}
	}
	return Total;
}

int32 UInventoryComponent::GetCountOfType(EAmmoType Type) const
{
	int32 Count = 0;
	for (const FAmmoSlot& Slot : Slots)
	{
		if (Slot.Type == Type)
		{
			Count += Slot.Quantity;
		}
	}
	return Count;
}

bool UInventoryComponent::GetTypeDef(EAmmoType Type, FAmmoTypeDef& OutDef) const
{
	if (const FAmmoTypeDef* Def = FindDef(Type))
	{
		OutDef = *Def;
		return true;
	}
	return false;
}

bool UInventoryComponent::CanAdd(EAmmoType Type) const
{
	const FAmmoTypeDef* Def = FindDef(Type);
	if (!Def)
	{
		return false;
	}
	return GetCurrentWeight() + Def->Weight <= WeightCapacity;
}

bool UInventoryComponent::TryAddAmmo(EAmmoType Type)
{
	const FAmmoTypeDef* Def = FindDef(Type);
	if (!Def)
	{
		return false;
	}

	if (GetCurrentWeight() + Def->Weight > WeightCapacity)
	{
		return false;
	}

	if (Def->bStackable)
	{
		// One slot per stackable type — find it or create it.
		for (FAmmoSlot& Slot : Slots)
		{
			if (Slot.Type == Type)
			{
				++Slot.Quantity;
				OnInventoryChanged.Broadcast();
				return true;
			}
		}

		FAmmoSlot NewSlot;
		NewSlot.Type = Type;
		NewSlot.Quantity = 1;
		Slots.Add(NewSlot);
	}
	else
	{
		// Non-stackable: always a fresh entry.
		FAmmoSlot NewSlot;
		NewSlot.Type = Type;
		NewSlot.Quantity = 1;
		Slots.Add(NewSlot);
	}

	OnInventoryChanged.Broadcast();
	return true;
}

bool UInventoryComponent::ConsumeOne(EAmmoType Type)
{
	for (int32 i = 0; i < Slots.Num(); ++i)
	{
		FAmmoSlot& Slot = Slots[i];
		if (Slot.Type != Type)
		{
			continue;
		}

		--Slot.Quantity;
		if (Slot.Quantity <= 0)
		{
			Slots.RemoveAt(i);
		}
		OnInventoryChanged.Broadcast();
		return true;
	}

	return false;
}
