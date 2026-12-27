// Copyright Donbass Drift Team. All Rights Reserved.

#include "Core/DDGameMode.h"
#include "Character/DDCharacter.h"
#include "Core/DDPlayerController.h"

ADDGameMode::ADDGameMode()
{
	DefaultPawnClass = ADDCharacter::StaticClass();
	PlayerControllerClass = ADDPlayerController::StaticClass();
}
