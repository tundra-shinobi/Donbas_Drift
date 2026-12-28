// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Vehicles/DDVehicleBase.h"
#include "DDVehicleBuchanka.generated.h"

/**
 * Konkrete Chaos-Vehicles-Klasse fuer den UAZ-452 "Buchanka" (1:1-Massstab: 4,44m x 1,94m x 2,10m, 4x4).
 * Agiles Allround-Flucht- & Schmuggelfahrzeug mit 4 Einstiegstueren und lebhaftem Kastenwagen-Fahrwerk.
 */
UCLASS()
class DONBAS_DRIFT_API ADDVehicleBuchanka : public ADDVehicleBase
{
	GENERATED_BODY()

public:
	ADDVehicleBuchanka(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void BuildGreyboxBodyVisuals() override;
	virtual bool UsesHeavyDieselTorqueCurve() const override { return false; }
};
