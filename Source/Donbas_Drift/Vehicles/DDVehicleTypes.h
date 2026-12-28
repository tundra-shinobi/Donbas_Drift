// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "DDVehicleTypes.generated.h"

/**
 * Fahrzeug-Archetypen im Vertical Slice (M1-04).
 */
UENUM(BlueprintType)
enum class EDDVehicleArchetype : uint8
{
	Buchanka_4x4 UMETA(DisplayName = "UAZ-452 Buchanka (4x4)"),
	KamAZ_6x6 UMETA(DisplayName = "KamAZ-6x6 Logistics Truck"),
	Ural_6x6 UMETA(DisplayName = "Ural-4320 Supply Truck")
};

/**
 * Einzelner Gegenstands-Stack im Fahrzeug-Kofferraum / Laderaum (M1-04 Basis fuer M2-03/M2-05).
 */
USTRUCT(BlueprintType)
struct DONBAS_DRIFT_API FDDTrunkItemEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trunk")
	FName ItemId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trunk", meta = (ClampMin = "1"))
	int32 Quantity = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trunk", meta = (ClampMin = "0.0"))
	float UnitWeightKg = 1.0f;

	float GetStackWeightKg() const
	{
		return FMath::Max(0, Quantity) * FMath::Max(0.0f, UnitWeightKg);
	}
};

/**
 * Datengetriebene Fahrzeug-Balancing-Zeile (Content/Data/Balancing/DT_VehicleConfig).
 * Alle Werte sind flache Skalare fuer verlustfreien CSV-Import und einfaches Editor-Balancing.
 */
USTRUCT(BlueprintType)
struct DONBAS_DRIFT_API FDDVehicleConfigRow : public FTableRowBase
{
	GENERATED_BODY()

	/** String-Table-Key in ST_UI fuer Switch-Readiness (Variante 0 <-> Variante 1). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FName DisplayNameStringKey = FName(TEXT("UI_VEH_BUCHANKA"));

	// --- 1:1 Chassis & Masse ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chassis", meta = (ClampMin = "100.0"))
	float ChassisMassKg = 1820.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chassis", meta = (ClampMin = "100.0"))
	float ChassisLengthCm = 444.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chassis", meta = (ClampMin = "100.0"))
	float ChassisWidthCm = 194.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chassis", meta = (ClampMin = "100.0"))
	float ChassisHeightCm = 210.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chassis", meta = (ClampMin = "10.0"))
	float GroundClearanceCm = 36.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chassis")
	float CenterOfMassOffsetXCm = 12.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chassis")
	float CenterOfMassOffsetZCm = -52.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chassis", meta = (ClampMin = "0.0"))
	float DragCoefficient = 0.46f;

	// --- Motor & Getriebe ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Engine", meta = (ClampMin = "10.0"))
	float MaxEngineTorqueNm = 440.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Engine", meta = (ClampMin = "500.0"))
	float MaxEngineRPM = 4600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Engine", meta = (ClampMin = "100.0"))
	float EngineIdleRPM = 850.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Engine", meta = (ClampMin = "0.0"))
	float EngineBrakeEffect = 0.06f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Engine", meta = (ClampMin = "0.1"))
	float EngineRevUpMOI = 4.2f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Engine", meta = (ClampMin = "10.0"))
	float EngineRevDownRate = 650.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Transmission", meta = (ClampMin = "0.5"))
	float FinalDriveRatio = 3.85f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Transmission", meta = (ClampMin = "500.0"))
	float ChangeUpRPM = 3900.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Transmission", meta = (ClampMin = "300.0"))
	float ChangeDownRPM = 1650.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Transmission", meta = (ClampMin = "0.05"))
	float GearChangeTimeSeconds = 0.28f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Transmission", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float FrontRearTorqueSplit = 0.50f;

	// --- Raeder, Lenkung, Federung & Bremsen ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wheels", meta = (ClampMin = "10.0"))
	float WheelRadiusCm = 37.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wheels", meta = (ClampMin = "5.0"))
	float WheelWidthCm = 22.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Steering", meta = (ClampMin = "5.0", ClampMax = "60.0"))
	float MaxSteerAngleDegrees = 38.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Steering", meta = (ClampMin = "0.2"))
	float SteeringInputRiseRate = 4.8f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Steering", meta = (ClampMin = "0.2"))
	float SteeringInputFallRate = 6.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wheels", meta = (ClampMin = "0.1"))
	float WheelFrictionMultiplier = 2.25f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wheels", meta = (ClampMin = "50.0"))
	float CorneringStiffness = 1150.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Suspension", meta = (ClampMin = "1.0"))
	float SuspensionMaxRaiseCm = 12.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Suspension", meta = (ClampMin = "1.0"))
	float SuspensionMaxDropCm = 14.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Suspension", meta = (ClampMin = "10.0"))
	float SuspensionSpringRate = 260.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Suspension", meta = (ClampMin = "0.0"))
	float SuspensionSpringPreload = 55.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Suspension", meta = (ClampMin = "0.05", ClampMax = "2.0"))
	float SuspensionDampingRatio = 0.46f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Suspension", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float RollbarScaling = 0.16f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Brakes", meta = (ClampMin = "100.0"))
	float MaxBrakeTorqueNm = 1850.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Brakes", meta = (ClampMin = "100.0"))
	float MaxHandbrakeTorqueNm = 3400.0f;

	// --- Sprit & Schlamm ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fuel", meta = (ClampMin = "1.0"))
	float FuelCapacityLiters = 55.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fuel", meta = (ClampMin = "0.0"))
	float InitialFuelLiters = 42.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fuel", meta = (ClampMin = "0.0"))
	float IdleFuelBurnLitersPerSec = 0.004f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fuel", meta = (ClampMin = "0.0"))
	float FullThrottleFuelBurnLitersPerSec = 0.038f;

	/** Skaliert den viskosen Rollwiderstand in ADDMudZoneActor-Schlammfeldern. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mud", meta = (ClampMin = "0.0"))
	float MudRollingDragMultiplier = 0.85f;

	/** Zusaetzlicher Traktionsabzug im tiefen Schlamm (0..0.8). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mud", meta = (ClampMin = "0.0", ClampMax = "0.8"))
	float MudExtraGripPenalty = 0.18f;

	// --- Stealth: Geraeusch- & EM-Signatur (Hook fuer M1-05 FPV-Drohnen) ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stealth", meta = (ClampMin = "0.0"))
	float EngineOffNoiseSignature = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stealth", meta = (ClampMin = "0.0"))
	float EngineIdleNoiseSignature = 0.32f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stealth", meta = (ClampMin = "0.0"))
	float EngineFullThrottleNoiseSignature = 0.78f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stealth", meta = (ClampMin = "0.0"))
	float RollingSpeedNoiseMaxSignature = 0.18f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stealth", meta = (ClampMin = "0.0"))
	float EngineOffEMSignature = 0.04f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stealth", meta = (ClampMin = "0.0"))
	float EngineOnEMSignature = 0.48f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stealth", meta = (ClampMin = "0.0"))
	float HeadlightsOnEMBonus = 0.12f;

	// --- Scheinwerfer, Kofferraum & Kamera ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lights", meta = (ClampMin = "0.0"))
	float HeadlightIntensityLumens = 4200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lights", meta = (ClampMin = "100.0"))
	float HeadlightAttenuationRadiusCm = 3600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lights", meta = (ClampMin = "5.0", ClampMax = "80.0"))
	float HeadlightOuterConeAngleDeg = 34.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trunk", meta = (ClampMin = "1"))
	int32 MaxTrunkSlots = 8;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trunk", meta = (ClampMin = "1.0"))
	float MaxTrunkWeightKg = 250.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera", meta = (ClampMin = "150.0"))
	float CameraArmLengthCm = 540.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	float CameraSocketOffsetZCm = 95.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera", meta = (ClampMin = "0.0"))
	float CameraLagSpeed = 10.0f;
};
