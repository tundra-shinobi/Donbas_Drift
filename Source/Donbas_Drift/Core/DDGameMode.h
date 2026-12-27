// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DDGameMode.generated.h"

/**
 * Standard-GameMode fuer Donbass Drift (verbindet ADDCharacter und ADDPlayerController).
 */
UCLASS()
class DONBAS_DRIFT_API ADDGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ADDGameMode();
};
