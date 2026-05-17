// Copyright Epic Games, Inc. All Rights Reserved.

#include "UnrealCaseGameMode.h"
#include "UnrealCaseCharacter.h"
#include "UObject/ConstructorHelpers.h"

AUnrealCaseGameMode::AUnrealCaseGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
