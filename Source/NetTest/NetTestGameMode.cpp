// Copyright Epic Games, Inc. All Rights Reserved.

#include "NetTestGameMode.h"
#include "NetTestCharacter.h"
#include "UObject/ConstructorHelpers.h"

ANetTestGameMode::ANetTestGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
