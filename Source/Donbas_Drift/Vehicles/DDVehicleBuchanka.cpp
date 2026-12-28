// Copyright Donbass Drift Team. All Rights Reserved.

#include "Vehicles/DDVehicleBuchanka.h"
#include "Materials/MaterialInterface.h"
#include "Vehicles/DDVehicleAccessComponent.h"
#include "Vehicles/DDVehicleWheel.h"

ADDVehicleBuchanka::ADDVehicleBuchanka(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	VehicleConfigRowName = FName(TEXT("Buchanka_UAZ452"));
	VehicleArchetype = EDDVehicleArchetype::Buchanka_4x4;

	HeadlightLocalOffsetLeftCm = FVector(232.0f, -68.0f, -27.0f);
	HeadlightLocalOffsetRightCm = FVector(232.0f, 68.0f, -27.0f);
	HeadlampLensSizeCm = FVector(6.0f, 22.0f, 20.0f);
	TaillightLocalOffsetLeftCm = FVector(-230.0f, -78.0f, -31.0f);
	TaillightLocalOffsetRightCm = FVector(-230.0f, 78.0f, -31.0f);
	TaillightLensSizeCm = FVector(6.0f, 14.0f, 24.0f);

	// 1:1 UAZ-452 Radstand 2.30m (X = +-115 cm), Spurweite 1.46m (Y = +-78 cm Aussenflanke)
	WheelDefinitions.Reset();

	FDDVehicleWheelDefinition FL;
	FL.WheelClass = UDDBuchankaWheelFront::StaticClass();
	FL.BoneName = FName(TEXT("Wheel_FL"));
	FL.LocalOffsetCm = FVector(118.0f, -80.0f, -85.5f);
	FL.bIsSteeredFront = true;
	FL.bHasHandbrake = false;
	WheelDefinitions.Add(FL);

	FDDVehicleWheelDefinition FR;
	FR.WheelClass = UDDBuchankaWheelFront::StaticClass();
	FR.BoneName = FName(TEXT("Wheel_FR"));
	FR.LocalOffsetCm = FVector(118.0f, 80.0f, -85.5f);
	FR.bIsSteeredFront = true;
	FR.bHasHandbrake = false;
	WheelDefinitions.Add(FR);

	FDDVehicleWheelDefinition RL;
	RL.WheelClass = UDDBuchankaWheelRear::StaticClass();
	RL.BoneName = FName(TEXT("Wheel_RL"));
	RL.LocalOffsetCm = FVector(-118.0f, -80.0f, -85.5f);
	RL.bIsSteeredFront = false;
	RL.bHasHandbrake = true;
	WheelDefinitions.Add(RL);

	FDDVehicleWheelDefinition RR;
	RR.WheelClass = UDDBuchankaWheelRear::StaticClass();
	RR.BoneName = FName(TEXT("Wheel_RR"));
	RR.LocalOffsetCm = FVector(-118.0f, 80.0f, -85.5f);
	RR.bIsSteeredFront = false;
	RR.bHasHandbrake = true;
	WheelDefinitions.Add(RR);

	if (VehicleAccessComponent != nullptr)
	{
		VehicleAccessComponent->InitializeDefaultBuchankaDoors();
	}
}

void ADDVehicleBuchanka::BuildGreyboxBodyVisuals()
{
	UMaterialInterface* BodyMat = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/LevelPrototyping/Materials/MI_PrototypeGrid_Gray.MI_PrototypeGrid_Gray")
	);
	UMaterialInterface* TrimMat = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/LevelPrototyping/Materials/MI_PrototypeGrid_Gray_02.MI_PrototypeGrid_Gray_02")
	);
	UMaterialInterface* DarkMat = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/LevelPrototyping/Materials/MI_PrototypeGrid_TopDark.MI_PrototypeGrid_TopDark")
	);

	// Charakteristische "Brotlaib"-Kastenform im 1:1-Massstab (4,44m x 1,94m x 2,10m, Bodenfreiheit 36cm)
	AddGreyboxBodyPart(TEXT("Buchanka_LowerLoafBody"), FVector(0.0f, 0.0f, 92.0f), FVector(436.0f, 190.0f, 108.0f), BodyMat);
	AddGreyboxBodyPart(TEXT("Buchanka_UpperCabinRoof"), FVector(-8.0f, 0.0f, 175.0f), FVector(404.0f, 180.0f, 62.0f), BodyMat);
	AddGreyboxBodyPart(TEXT("Buchanka_WindshieldVisor"), FVector(198.0f, 0.0f, 166.0f), FVector(10.0f, 162.0f, 44.0f), DarkMat, FRotator(-14.0f, 0.0f, 0.0f));
	AddGreyboxBodyPart(TEXT("Buchanka_FrontBumper"), FVector(222.0f, 0.0f, 48.0f), FVector(14.0f, 194.0f, 18.0f), TrimMat);
	AddGreyboxBodyPart(TEXT("Buchanka_RearBumper"), FVector(-222.0f, 0.0f, 48.0f), FVector(14.0f, 194.0f, 18.0f), TrimMat);
	AddGreyboxBodyPart(TEXT("Buchanka_RoofRack"), FVector(-25.0f, 0.0f, 209.0f), FVector(260.0f, 152.0f, 6.0f), TrimMat);
}
