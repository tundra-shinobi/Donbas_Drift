// Copyright Donbass Drift Team. All Rights Reserved.

#include "Vehicles/DDChaosWheeledVehicleMovementComponent.h"
#include "Chaos/ChaosEngineInterface.h"
#include "Chaos/PBDSuspensionConstraintData.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "PhysicsEngine/BodyInstance.h"

UDDChaosWheeledVehicleMovementComponent::UDDChaosWheeledVehicleMovementComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bReverseAsBrake = true;
	bThrottleAsBrake = true;
	bRequiresControllerForInputs = false;
	IdleBrakeInput = 0.05f;
	StopThreshold = 10.0f;
	WrongDirectionThreshold = 100.0f;
}

bool UDDChaosWheeledVehicleMovementComponent::HasRiggedSkeletalPhysicsAsset() const
{
	const USkeletalMeshComponent* SkelComp = Cast<USkeletalMeshComponent>(UpdatedComponent);
	return SkelComp != nullptr
		&& SkelComp->GetSkeletalMeshAsset() != nullptr
		&& SkelComp->GetPhysicsAsset() != nullptr;
}

bool UDDChaosWheeledVehicleMovementComponent::CanCreateVehicle() const
{
	if (UpdatedComponent == nullptr || UpdatedPrimitive == nullptr || WheelSetups.IsEmpty())
	{
		return false;
	}

	if (HasRiggedSkeletalPhysicsAsset())
	{
		return Super::CanCreateVehicle();
	}

	for (const FChaosWheelSetup& Setup : WheelSetups)
	{
		if (Setup.WheelClass == nullptr)
		{
			return false;
		}
	}

	return true;
}

FVector UDDChaosWheeledVehicleMovementComponent::GetWheelRestingPosition(const FChaosWheelSetup& WheelSetup)
{
	if (HasRiggedSkeletalPhysicsAsset())
	{
		return Super::GetWheelRestingPosition(WheelSetup);
	}

	FVector LocalOffset = WheelSetup.AdditionalOffset;
	if (WheelSetup.WheelClass != nullptr)
	{
		if (const UChaosVehicleWheel* WheelCDO = WheelSetup.WheelClass.GetDefaultObject())
		{
			LocalOffset += WheelCDO->Offset;
		}
	}
	return LocalOffset;
}

FVector UDDChaosWheeledVehicleMovementComponent::GetWheelLocalRestingLocation(const int32 WheelIndex) const
{
	if (!WheelSetups.IsValidIndex(WheelIndex))
	{
		return FVector::ZeroVector;
	}

	const FChaosWheelSetup& Setup = WheelSetups[WheelIndex];
	if (HasRiggedSkeletalPhysicsAsset())
	{
		FVector ExtraOffset = Setup.AdditionalOffset;
		if (Setup.WheelClass != nullptr)
		{
			if (const UChaosVehicleWheel* WheelCDO = Setup.WheelClass.GetDefaultObject())
			{
				ExtraOffset += WheelCDO->Offset;
			}
		}
		return LocateBoneOffset(Setup.BoneName, ExtraOffset);
	}

	FVector LocalOffset = Setup.AdditionalOffset;
	if (Setup.WheelClass != nullptr)
	{
		if (const UChaosVehicleWheel* WheelCDO = Setup.WheelClass.GetDefaultObject())
		{
			LocalOffset += WheelCDO->Offset;
		}
	}
	return LocalOffset;
}

void UDDChaosWheeledVehicleMovementComponent::FixupSkeletalMesh()
{
	if (HasRiggedSkeletalPhysicsAsset())
	{
		Super::FixupSkeletalMesh();
		return;
	}

	ReleaseNonSkeletalSuspensionConstraints();

	if (UpdatedPrimitive == nullptr || !VehicleSimulationPT.IsValid())
	{
		return;
	}

	FBodyInstance* TargetInstance = UpdatedPrimitive->GetBodyInstance();
	if (TargetInstance == nullptr || !FPhysicsInterface::IsValid(TargetInstance->GetPhysicsActor()))
	{
		return;
	}

	FPhysicsCommand::ExecuteWrite(TargetInstance->GetPhysicsActor(), [&](const FPhysicsActorHandle& Chassis)
	{
		for (int32 WheelIdx = 0; WheelIdx < WheelSetups.Num(); ++WheelIdx)
		{
			if (!Wheels.IsValidIndex(WheelIdx) || Wheels[WheelIdx] == nullptr)
			{
				continue;
			}

			const FVector LocalWheelPos = GetWheelRestingPosition(WheelSetups[WheelIdx]);
			FPhysicsConstraintHandle ConstraintHandle = FPhysicsInterface::CreateSuspension(Chassis, LocalWheelPos);
			if (ConstraintHandle.IsValid())
			{
				UChaosVehicleWheel* Wheel = Wheels[WheelIdx];
				PrimitiveSuspensionConstraints.Add(ConstraintHandle);

				if (Chaos::FSuspensionConstraint* Constraint = static_cast<Chaos::FSuspensionConstraint*>(ConstraintHandle.Constraint))
				{
					Constraint->SetHardstopStiffness(1.0f);
					Constraint->SetSpringStiffness(Chaos::MToCm(Wheel->SpringRate) * 0.25f);
					Constraint->SetSpringPreload(Chaos::MToCm(Wheel->SpringPreload));
					Constraint->SetSpringDamping(Wheel->SuspensionDampingRatio * 5.0f);
					Constraint->SetMinLength(-Wheel->SuspensionMaxRaise);
					Constraint->SetMaxLength(Wheel->SuspensionMaxDrop);
					Constraint->SetAxis(-Wheel->SuspensionAxis);
				}
			}
		}
	});

	VehicleSimulationPT->UpdateConstraintHandles(PrimitiveSuspensionConstraints);
}

void UDDChaosWheeledVehicleMovementComponent::WakeVehicleRigidBody()
{
	VehicleState.bSleeping = false;
	VehicleState.SleepCounter = 0;
	SetSleeping(false);

	if (!HasRiggedSkeletalPhysicsAsset())
	{
		if (FBodyInstance* TargetInstance = GetBodyInstance())
		{
			if (!TargetInstance->IsPhysicsDisabled() && TargetInstance->IsNonKinematic())
			{
				TargetInstance->WakeInstance();
			}
		}
		else if (UpdatedPrimitive != nullptr)
		{
			UpdatedPrimitive->WakeAllRigidBodies();
		}
	}
}

void UDDChaosWheeledVehicleMovementComponent::ProcessSleeping(const FControlInputs& ControlInputs)
{
	Super::ProcessSleeping(ControlInputs);

	if (HasRiggedSkeletalPhysicsAsset())
	{
		return;
	}

	// UE5 UChaosVehicleMovementComponent::WakeAllEnabledRigidBodies() weckt intern nur USkeletalMeshComponent::Bodies.
	// Fuer unser 1:1-Greybox-Chassis (UBoxComponent) synchronisieren wir den Chaos-Sleep-Zustand direkt auf dem BodyInstance.
	FBodyInstance* TargetInstance = GetBodyInstance();
	if (TargetInstance == nullptr || TargetInstance->IsPhysicsDisabled() || !TargetInstance->IsNonKinematic())
	{
		return;
	}

	const bool bHasActiveDriverInput =
		(FMath::Abs(RawThrottleInput) > KINDA_SMALL_NUMBER)
		|| (FMath::Abs(RawBrakeInput) > KINDA_SMALL_NUMBER)
		|| (FMath::Abs(RawSteeringInput) > KINDA_SMALL_NUMBER)
		|| (ControlInputs.ThrottleInput > KINDA_SMALL_NUMBER)
		|| (ControlInputs.BrakeInput > KINDA_SMALL_NUMBER)
		|| (FMath::Abs(ControlInputs.SteeringInput) > KINDA_SMALL_NUMBER);

	if (bHasActiveDriverInput || !VehicleState.bSleeping)
	{
		VehicleState.bSleeping = false;
		VehicleState.SleepCounter = 0;
		if (!TargetInstance->IsInstanceAwake())
		{
			TargetInstance->WakeInstance();
		}
	}
	else if (VehicleState.bSleeping && TargetInstance->IsInstanceAwake())
	{
		TargetInstance->PutInstanceToSleep();
	}
}

void UDDChaosWheeledVehicleMovementComponent::ReleaseNonSkeletalSuspensionConstraints()
{
	for (FPhysicsConstraintHandle& Handle : PrimitiveSuspensionConstraints)
	{
		if (Handle.IsValid())
		{
			FPhysicsCommand::ExecuteWrite(Handle, [&](const FPhysicsConstraintHandle&)
			{
				FPhysicsInterface::ReleaseConstraint(Handle);
			});
		}
	}
	PrimitiveSuspensionConstraints.Empty();
}

void UDDChaosWheeledVehicleMovementComponent::OnDestroyPhysicsState()
{
	ReleaseNonSkeletalSuspensionConstraints();
	Super::OnDestroyPhysicsState();
}
