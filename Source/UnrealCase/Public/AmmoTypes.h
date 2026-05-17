// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "AmmoTypes.generated.h"

class UTexture2D;

UENUM(BlueprintType)
enum class EAmmoType : uint8
{
	Type1 UMETA(DisplayName = "Type 1 (5kg)"),
	Type2 UMETA(DisplayName = "Type 2 (10kg)"),
	Type3 UMETA(DisplayName = "Type 3 (15kg)"),
};

/** Per-type metadata. Row name in DT_AmmoTypes must match the EAmmoType value name (Type1, Type2, Type3). */
USTRUCT(BlueprintType)
struct FAmmoTypeDef : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float Weight = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bStackable = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> Icon = nullptr;
};

/** One inventory entry. Stackable types accumulate Quantity in a single slot; non-stackable always have Quantity == 1. */
USTRUCT(BlueprintType)
struct FAmmoSlot
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	EAmmoType Type = EAmmoType::Type1;

	UPROPERTY(BlueprintReadOnly)
	int32 Quantity = 0;
};
