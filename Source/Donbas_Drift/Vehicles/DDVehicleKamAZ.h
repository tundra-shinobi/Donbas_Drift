// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Vehicles/DDVehicleBase.h"
#include "DDVehicleKamAZ.generated.h"

/**
 * Konkrete Chaos-Vehicles-Klasse fuer den KamAZ-6x6 Logistik-LKW (1:1-Massstab: 7,96m x 2,50m x 3,10m, 3 Achsen / 6 Raeder).
 * Primaeres Logistikfahrzeug auf der "Todesstrasse" (Zone 2) mit Traegheit, hohem Diesel-Drehmoment und grosser Ladeflaeche.
 */
UCLASS()
class DONBAS_DRIFT_API ADDVehicleKamAZ : public ADDVehicleBase
{
	GENERATED_BODY()

public:
	ADDVehicleKamAZ(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void BuildGreyboxBodyVisuals() override;
	virtual bool UsesHeavyDieselTorqueCurve() const override { return true; }
};
