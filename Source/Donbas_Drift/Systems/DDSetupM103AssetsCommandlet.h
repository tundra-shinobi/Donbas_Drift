// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "DDSetupM103AssetsCommandlet.generated.h"

/**
 * Headless UE5-Editor-Commandlet fuer Ticket M1-03:
 * Erzeugt nativ die Enhanced-Input-Assets (IA_Sprint, IA_Crouch, IA_Interact, IMC_DDOnFoot, IMC_DDInVehicle),
 * importiert DT_CharacterMovement & DT_InjuryConfig als UDataTable-Assets und aktualisiert L_Corridor_Greybox.
 *
 * Aufruf:
 * UnrealEditor-Cmd.exe Donbas_Drift.uproject -run=DDSetupM103Assets -NoShaderCompile -NullRHI -unattended -nopause
 */
UCLASS()
class DONBAS_DRIFT_API UDDSetupM103AssetsCommandlet : public UCommandlet
{
	GENERATED_BODY()

public:
	UDDSetupM103AssetsCommandlet();

	virtual int32 Main(const FString& Params) override;
};
