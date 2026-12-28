// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "DDSetupM104AssetsCommandlet.generated.h"

/**
 * Idempotentes Editor-Commandlet fuer Ticket M1-04 (Chaos Vehicles):
 * - Importiert DT_VehicleConfig aus Content/Data/Balancing/DT_VehicleConfig.csv
 * - Erzeugt UPhysicalMaterials PM_DDAsphalt & PM_DDMud unter Content/Data/Physics/
 * - Erzeugt alle 6 Fahrzeug-InputActions unter Content/Input/Actions/
 * - Aktualisiert IMC_DDInVehicle (Gas, Bremse/Rueckwaerts, Lenkung, Handbremse, Motor [M], Licht [L], Aussteigen [E], Look)
 * - Aktualisiert L_Corridor_Greybox mit Buchanka, KamAZ-6x6, Bodenwellen und 3 Schlamm-Zonen
 */
UCLASS()
class DONBAS_DRIFT_API UDDSetupM104AssetsCommandlet : public UCommandlet
{
	GENERATED_BODY()

public:
	UDDSetupM104AssetsCommandlet();

	virtual int32 Main(const FString& Params) override;
};
