// Copyright Donbass Drift Team. All Rights Reserved.

#include "Vehicles/DDVehicleWheel.h"
#include "Vehicles/DDVehicleTypes.h"

UDDVehicleWheelBase::UDDVehicleWheelBase()
{
	SweepShape = ESweepShape::Spherecast;
	SweepType = ESweepType::SimpleSweep;
	SuspensionAxis = FVector(0.0f, 0.0f, -1.0f);
	SuspensionSmoothing = 2;
	WheelLoadRatio = 0.55f;
	bAffectedByEngine = true;
	bAffectedByBrake = true;
	bABSEnabled = false;
	bTractionControlEnabled = false;
}

void UDDVehicleWheelBase::ApplyConfigFromRow(
	const FDDVehicleConfigRow& Row,
	const bool bIsSteeredFront,
	const bool bHasHandbrake)
{
	WheelRadius = Row.WheelRadiusCm;
	WheelWidth = Row.WheelWidthCm;
	FrictionForceMultiplier = Row.WheelFrictionMultiplier;
	CorneringStiffness = Row.CorneringStiffness;
	SuspensionMaxRaise = Row.SuspensionMaxRaiseCm;
	SuspensionMaxDrop = Row.SuspensionMaxDropCm;
	SpringRate = Row.SuspensionSpringRate;
	SpringPreload = Row.SuspensionSpringPreload;
	SuspensionDampingRatio = Row.SuspensionDampingRatio;
	RollbarScaling = Row.RollbarScaling;
	MaxBrakeTorque = Row.MaxBrakeTorqueNm;
	MaxHandBrakeTorque = Row.MaxHandbrakeTorqueNm;

	bAffectedBySteering = bIsSteeredFront;
	MaxSteerAngle = bIsSteeredFront ? Row.MaxSteerAngleDegrees : 0.0f;
	bAffectedByHandbrake = bHasHandbrake;
	bAffectedByEngine = true;
	AxleType = bIsSteeredFront ? EAxleType::Front : EAxleType::Rear;
}

UDDBuchankaWheelFront::UDDBuchankaWheelFront()
{
	AxleType = EAxleType::Front;
	WheelRadius = 37.5f;
	WheelWidth = 22.0f;
	WheelMass = 24.0f;
	bAffectedBySteering = true;
	bAffectedByHandbrake = false;
	MaxSteerAngle = 38.0f;
	FrictionForceMultiplier = 2.25f;
	CorneringStiffness = 1150.0f;
	SuspensionMaxRaise = 12.0f;
	SuspensionMaxDrop = 14.0f;
	SpringRate = 260.0f;
	SpringPreload = 55.0f;
	SuspensionDampingRatio = 0.46f;
	RollbarScaling = 0.16f;
	MaxBrakeTorque = 1850.0f;
	MaxHandBrakeTorque = 3400.0f;
}

UDDBuchankaWheelRear::UDDBuchankaWheelRear()
{
	AxleType = EAxleType::Rear;
	WheelRadius = 37.5f;
	WheelWidth = 22.0f;
	WheelMass = 24.0f;
	bAffectedBySteering = false;
	bAffectedByHandbrake = true;
	MaxSteerAngle = 0.0f;
	FrictionForceMultiplier = 2.25f;
	CorneringStiffness = 1150.0f;
	SuspensionMaxRaise = 12.0f;
	SuspensionMaxDrop = 14.0f;
	SpringRate = 260.0f;
	SpringPreload = 55.0f;
	SuspensionDampingRatio = 0.46f;
	RollbarScaling = 0.16f;
	MaxBrakeTorque = 1850.0f;
	MaxHandBrakeTorque = 3400.0f;
}

UDDKamAZWheelFront::UDDKamAZWheelFront()
{
	AxleType = EAxleType::Front;
	WheelRadius = 54.0f;
	WheelWidth = 34.0f;
	WheelMass = 85.0f;
	bAffectedBySteering = true;
	bAffectedByHandbrake = false;
	MaxSteerAngle = 30.0f;
	FrictionForceMultiplier = 2.05f;
	CorneringStiffness = 1400.0f;
	SuspensionMaxRaise = 15.0f;
	SuspensionMaxDrop = 18.0f;
	SpringRate = 820.0f;
	SpringPreload = 175.0f;
	SuspensionDampingRatio = 0.62f;
	RollbarScaling = 0.24f;
	MaxBrakeTorque = 4800.0f;
	MaxHandBrakeTorque = 8800.0f;
}

UDDKamAZWheelMiddle::UDDKamAZWheelMiddle()
{
	AxleType = EAxleType::Rear;
	WheelRadius = 54.0f;
	WheelWidth = 34.0f;
	WheelMass = 85.0f;
	bAffectedBySteering = false;
	bAffectedByHandbrake = true;
	MaxSteerAngle = 0.0f;
	FrictionForceMultiplier = 2.05f;
	CorneringStiffness = 1400.0f;
	SuspensionMaxRaise = 15.0f;
	SuspensionMaxDrop = 18.0f;
	SpringRate = 820.0f;
	SpringPreload = 175.0f;
	SuspensionDampingRatio = 0.62f;
	RollbarScaling = 0.24f;
	MaxBrakeTorque = 4800.0f;
	MaxHandBrakeTorque = 8800.0f;
}

UDDKamAZWheelRear::UDDKamAZWheelRear()
{
	AxleType = EAxleType::Rear;
	WheelRadius = 54.0f;
	WheelWidth = 34.0f;
	WheelMass = 85.0f;
	bAffectedBySteering = false;
	bAffectedByHandbrake = true;
	MaxSteerAngle = 0.0f;
	FrictionForceMultiplier = 2.05f;
	CorneringStiffness = 1400.0f;
	SuspensionMaxRaise = 15.0f;
	SuspensionMaxDrop = 18.0f;
	SpringRate = 820.0f;
	SpringPreload = 175.0f;
	SuspensionDampingRatio = 0.62f;
	RollbarScaling = 0.24f;
	MaxBrakeTorque = 4800.0f;
	MaxHandBrakeTorque = 8800.0f;
}
