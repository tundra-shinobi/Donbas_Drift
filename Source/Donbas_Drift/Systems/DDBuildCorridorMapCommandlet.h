// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "DDBuildCorridorMapCommandlet.generated.h"

/**
 * Headless UE5-Editor-Commandlet zur nativen Erzeugung und Speicherung
 * der 1x1-km Greybox-Map "/Game/Maps/L_Corridor_Greybox" (M1-02).
 *
 * Aufruf:
 * UnrealEditor-Cmd.exe Donbas_Drift.uproject -run=DDBuildCorridorMap -NoShaderCompile -unattended -nopause
 */
UCLASS()
class DONBAS_DRIFT_API UDDBuildCorridorMapCommandlet : public UCommandlet
{
	GENERATED_BODY()

public:
	UDDBuildCorridorMapCommandlet();

	virtual int32 Main(const FString& Params) override;
};
