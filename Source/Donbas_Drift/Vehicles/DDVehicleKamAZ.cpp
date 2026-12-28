// Copyright Donbass Drift Team. All Rights Reserved.

#include "Vehicles/DDVehicleKamAZ.h"
#include "Materials/MaterialInterface.h"
#include "Vehicles/DDVehicleAccessComponent.h"
#include "Vehicles/DDVehicleWheel.h"

ADDVehicleKamAZ::ADDVehicleKamAZ(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	VehicleConfigRowName = FName(TEXT("KamAZ_6x6"));
	VehicleArchetype = EDDVehicleArchetype::KamAZ_6x6;

	HeadlightLocalOffsetLeftCm = FVector(405.0f, -94.0f, -66.0f);
	HeadlightLocalOffsetRightCm = FVector(405.0f, 94.0f, -66.0f);
	HeadlampLensSizeCm = FVector(6.0f, 28.0f, 18.0f);
	HeadlampLensLocalXCm = 389.0f;
	TaillightLocalOffsetLeftCm = FVector(-404.0f, -102.0f, -54.0f);
	TaillightLocalOffsetRightCm = FVector(-404.0f, 102.0f, -54.0f);
	TaillightLensSizeCm = FVector(6.0f, 26.0f, 16.0f);
	TaillightLensLocalXCm = -396.5f;

	// 1:1 KamAZ-4310/5350 6x6 Dreiachser: Vorderachse +255 cm, Tandem-Hinterachsen -125 cm & -265 cm, Breite 2.50m (Y = +-105 cm)
	WheelDefinitions.Reset();

	FDDVehicleWheelDefinition FL;
	FL.WheelClass = UDDKamAZWheelFront::StaticClass();
	FL.BoneName = FName(TEXT("Wheel_FL"));
	FL.LocalOffsetCm = FVector(255.0f, -106.0f, -124.0f);
	FL.bIsSteeredFront = true;
	FL.bHasHandbrake = false;
	WheelDefinitions.Add(FL);

	FDDVehicleWheelDefinition FR;
	FR.WheelClass = UDDKamAZWheelFront::StaticClass();
	FR.BoneName = FName(TEXT("Wheel_FR"));
	FR.LocalOffsetCm = FVector(255.0f, 106.0f, -124.0f);
	FR.bIsSteeredFront = true;
	FR.bHasHandbrake = false;
	WheelDefinitions.Add(FR);

	FDDVehicleWheelDefinition ML;
	ML.WheelClass = UDDKamAZWheelMiddle::StaticClass();
	ML.BoneName = FName(TEXT("Wheel_ML"));
	ML.LocalOffsetCm = FVector(-125.0f, -106.0f, -124.0f);
	ML.bIsSteeredFront = false;
	ML.bHasHandbrake = true;
	WheelDefinitions.Add(ML);

	FDDVehicleWheelDefinition MR;
	MR.WheelClass = UDDKamAZWheelMiddle::StaticClass();
	MR.BoneName = FName(TEXT("Wheel_MR"));
	MR.LocalOffsetCm = FVector(-125.0f, 106.0f, -124.0f);
	MR.bIsSteeredFront = false;
	MR.bHasHandbrake = true;
	WheelDefinitions.Add(MR);

	FDDVehicleWheelDefinition RL;
	RL.WheelClass = UDDKamAZWheelRear::StaticClass();
	RL.BoneName = FName(TEXT("Wheel_RL"));
	RL.LocalOffsetCm = FVector(-265.0f, -106.0f, -124.0f);
	RL.bIsSteeredFront = false;
	RL.bHasHandbrake = true;
	WheelDefinitions.Add(RL);

	FDDVehicleWheelDefinition RR;
	RR.WheelClass = UDDKamAZWheelRear::StaticClass();
	RR.BoneName = FName(TEXT("Wheel_RR"));
	RR.LocalOffsetCm = FVector(-265.0f, 106.0f, -124.0f);
	RR.bIsSteeredFront = false;
	RR.bHasHandbrake = true;
	WheelDefinitions.Add(RR);

	if (VehicleAccessComponent != nullptr)
	{
		VehicleAccessComponent->InitializeDefaultKamAZDoors();
	}
}

void ADDVehicleKamAZ::BuildGreyboxBodyVisuals()
{
	UMaterialInterface* CabMat = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/LevelPrototyping/Materials/MI_PrototypeGrid_Gray.MI_PrototypeGrid_Gray")
	);
	UMaterialInterface* TarpMat = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/LevelPrototyping/Materials/MI_PrototypeGrid_Gray_02.MI_PrototypeGrid_Gray_02")
	);
	UMaterialInterface* FrameMat = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/LevelPrototyping/Materials/MI_PrototypeGrid_TopDark.MI_PrototypeGrid_TopDark")
	);

	// Charakteristische kastenfoermige KamAZ-6x6 Frontlenker-Silhouette im exakten 1:1-Massstab (7,96m x 2,50m x 3,10m)
	AddGreyboxBodyPart(TEXT("KamAZ_ChassisFrameRails"), FVector(-10.0f, 0.0f, 88.0f), FVector(776.0f, 110.0f, 34.0f), FrameMat);
	AddGreyboxBodyPart(TEXT("KamAZ_FrontBumper"), FVector(392.0f, 0.0f, 78.0f), FVector(18.0f, 248.0f, 28.0f), FrameMat);
	AddGreyboxBodyPart(TEXT("KamAZ_CabOverEngineLower"), FVector(285.0f, 0.0f, 150.0f), FVector(205.0f, 246.0f, 112.0f), CabMat);
	AddGreyboxBodyPart(TEXT("KamAZ_CabOverEngineUpper"), FVector(280.0f, 0.0f, 246.0f), FVector(192.0f, 238.0f, 84.0f), CabMat);
	AddGreyboxBodyPart(TEXT("KamAZ_Windshield"), FVector(380.0f, 0.0f, 242.0f), FVector(10.0f, 216.0f, 62.0f), FrameMat, FRotator(-6.0f, 0.0f, 0.0f));
	AddGreyboxBodyPart(TEXT("KamAZ_SideFuelTankLeft"), FVector(95.0f, -104.0f, 92.0f), FVector(125.0f, 42.0f, 48.0f), FrameMat);
	AddGreyboxBodyPart(TEXT("KamAZ_SpareTireBehindCab"), FVector(152.0f, 0.0f, 168.0f), FVector(36.0f, 108.0f, 108.0f), FrameMat);
	AddGreyboxBodyPart(TEXT("KamAZ_CargoFlatbed"), FVector(-140.0f, 0.0f, 126.0f), FVector(510.0f, 248.0f, 36.0f), FrameMat);
	AddGreyboxBodyPart(TEXT("KamAZ_CargoCanopyTarp"), FVector(-140.0f, 0.0f, 226.0f), FVector(504.0f, 242.0f, 164.0f), TarpMat);
}
