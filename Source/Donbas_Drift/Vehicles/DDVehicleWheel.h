// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ChaosVehicleWheel.h"
#include "DDVehicleWheel.generated.h"

struct FDDVehicleConfigRow;

/**
 * Gemeinsame Basis fuer Chaos-Fahrzeugraeder in Donbass Drift (Spherecast fuer weiche Fahrt ueber Bodenwellen).
 */
UCLASS()
class DONBAS_DRIFT_API UDDVehicleWheelBase : public UChaosVehicleWheel
{
	GENERATED_BODY()

public:
	UDDVehicleWheelBase();

	/** Aktualisiert die Rad-Eigenschaften aus einer DT_VehicleConfig-Zeile. */
	void ApplyConfigFromRow(const FDDVehicleConfigRow& Row, bool bIsSteeredFront, bool bHasHandbrake);
};

/** Vorderachse UAZ-452 "Buchanka" (4x4, gelenkt). */
UCLASS()
class DONBAS_DRIFT_API UDDBuchankaWheelFront : public UDDVehicleWheelBase
{
	GENERATED_BODY()

public:
	UDDBuchankaWheelFront();
};

/** Hinterachse UAZ-452 "Buchanka" (4x4, Handbremse). */
UCLASS()
class DONBAS_DRIFT_API UDDBuchankaWheelRear : public UDDVehicleWheelBase
{
	GENERATED_BODY()

public:
	UDDBuchankaWheelRear();
};

/** Vorderachse KamAZ-6x6 / Ural-4320 (6x6, gelenkt). */
UCLASS()
class DONBAS_DRIFT_API UDDKamAZWheelFront : public UDDVehicleWheelBase
{
	GENERATED_BODY()

public:
	UDDKamAZWheelFront();
};

/** Mittelachse KamAZ-6x6 / Ural-4320 (6x6, angetrieben + Handbremse). */
UCLASS()
class DONBAS_DRIFT_API UDDKamAZWheelMiddle : public UDDVehicleWheelBase
{
	GENERATED_BODY()

public:
	UDDKamAZWheelMiddle();
};

/** Hinterachse KamAZ-6x6 / Ural-4320 (6x6, angetrieben + Handbremse). */
UCLASS()
class DONBAS_DRIFT_API UDDKamAZWheelRear : public UDDVehicleWheelBase
{
	GENERATED_BODY()

public:
	UDDKamAZWheelRear();
};
