// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "DDGameInstance.generated.h"

/**
 * Zentrale C++20 GameInstance fuer Donbass Drift.
 */
UCLASS()
class DONBAS_DRIFT_API UDDGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;
};
