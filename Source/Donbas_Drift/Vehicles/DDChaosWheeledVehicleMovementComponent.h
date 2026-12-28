// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "DDChaosWheeledVehicleMovementComponent.generated.h"

/**
 * Erweiterte Chaos-Vehicles-Movement-Komponente fuer Donbass Drift.
 * Erlaubt sowohl den sofortigen Betrieb auf einem 1:1-Greybox-RigidBody (UBoxComponent/UStaticMeshComponent)
 * inkl. nativer Chaos-PBD-Suspension-Constraints als auch spaeter (M3-01 / Upgrade B->A) den nahtlosen Wechsel
 * auf ein geriggtes USkeletalMesh + UPhysicsAsset ohne Code-Umbau.
 */
UCLASS(ClassGroup = (DonbassDrift), meta = (BlueprintSpawnableComponent))
class DONBAS_DRIFT_API UDDChaosWheeledVehicleMovementComponent : public UChaosWheeledVehicleMovementComponent
{
	GENERATED_BODY()

public:
	UDDChaosWheeledVehicleMovementComponent(const FObjectInitializer& ObjectInitializer);

	virtual bool CanCreateVehicle() const override;
	virtual void OnDestroyPhysicsState() override;

	/** Weckt den aktiven Chassis-RigidBody zuverlaessig auf (auch wenn UpdatedComponent eine UBoxComponent statt USkeletalMesh ist). */
	void WakeVehicleRigidBody();

	/** Liefert die Ruheposition eines Rads im lokalen Chassis-Koordinatensystem. */
	FVector GetWheelLocalRestingLocation(int32 WheelIndex) const;

protected:
	virtual void FixupSkeletalMesh() override;
	virtual FVector GetWheelRestingPosition(const FChaosWheelSetup& WheelSetup) override;
	virtual void ProcessSleeping(const FControlInputs& ControlInputs) override;

private:
	bool HasRiggedSkeletalPhysicsAsset() const;
	void ReleaseNonSkeletalSuspensionConstraints();

	/** Eigene PBD-Suspension-Constraints, falls UpdatedComponent kein USkeletalMesh+UPhysicsAsset nutzt. */
	TArray<FPhysicsConstraintHandle> PrimitiveSuspensionConstraints;
};
