// Copyright Donbass Drift Team. All Rights Reserved.

#include "Vehicles/DDMudZoneActor.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Misc/PackageName.h"
#include "PhysicalMaterials/PhysicalMaterial.h"

ADDMudZoneActor::ADDMudZoneActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	MudBedMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MudBedMesh"));
	MudBedMesh->SetupAttachment(SceneRoot);
	MudBedMesh->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
	MudBedMesh->SetGenerateOverlapEvents(false);

	MudOverlapBox = CreateDefaultSubobject<UBoxComponent>(TEXT("MudOverlapBox"));
	MudOverlapBox->SetupAttachment(SceneRoot);
	MudOverlapBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	MudOverlapBox->SetCollisionObjectType(ECC_WorldStatic);
	MudOverlapBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	MudOverlapBox->SetCollisionResponseToChannel(ECC_Vehicle, ECR_Overlap);
	MudOverlapBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	MudOverlapBox->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Overlap);
	MudOverlapBox->SetGenerateOverlapEvents(true);
	MudOverlapBox->SetBoxExtent(FVector(1200.0f, 500.0f, 90.0f));
	MudOverlapBox->SetRelativeLocation(FVector(0.0f, 0.0f, 90.0f));
}

void ADDMudZoneActor::BeginPlay()
{
	if (MudPhysicalMaterial == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Data/Physics/PM_DDMud")))
	{
		MudPhysicalMaterial = LoadObject<UPhysicalMaterial>(nullptr, TEXT("/Game/Data/Physics/PM_DDMud.PM_DDMud"));
	}

	if (MudPhysicalMaterial != nullptr && MudBedMesh != nullptr)
	{
		MudBedMesh->SetPhysMaterialOverride(MudPhysicalMaterial);
	}

	Super::BeginPlay();
}

void ADDMudZoneActor::ConfigureMudZone(
	const FVector& ZoneSizeCm,
	UMaterialInterface* VisualMaterial,
	UPhysicalMaterial* MudPhysMat)
{
	UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/LevelPrototyping/Meshes/SM_Cube.SM_Cube"));
	if (CubeMesh == nullptr)
	{
		CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	}

	if (MudPhysMat != nullptr)
	{
		MudPhysicalMaterial = MudPhysMat;
	}
	else if (MudPhysicalMaterial == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Data/Physics/PM_DDMud")))
	{
		MudPhysicalMaterial = LoadObject<UPhysicalMaterial>(nullptr, TEXT("/Game/Data/Physics/PM_DDMud.PM_DDMud"));
	}

	const float BedHeightCm = FMath::Max(4.0f, ZoneSizeCm.Z);
	if (MudBedMesh != nullptr && CubeMesh != nullptr)
	{
		const FBox LocalBounds = CubeMesh->GetBoundingBox();
		const FVector SafeLocalSize = LocalBounds.GetSize().ComponentMax(FVector(1.0f, 1.0f, 1.0f));
		const FVector Scale3D(
			ZoneSizeCm.X / SafeLocalSize.X,
			ZoneSizeCm.Y / SafeLocalSize.Y,
			BedHeightCm / SafeLocalSize.Z
		);
		const FVector LocalCenterOffset = LocalBounds.GetCenter() * Scale3D;

		MudBedMesh->SetStaticMesh(CubeMesh);
		MudBedMesh->SetRelativeScale3D(Scale3D);
		MudBedMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 0.5f * BedHeightCm) - LocalCenterOffset);

		if (VisualMaterial != nullptr)
		{
			const int32 NumMats = FMath::Max(1, MudBedMesh->GetNumMaterials());
			for (int32 MatIdx = 0; MatIdx < NumMats; ++MatIdx)
			{
				MudBedMesh->SetMaterial(MatIdx, VisualMaterial);
			}
		}

		if (MudPhysicalMaterial != nullptr)
		{
			MudBedMesh->SetPhysMaterialOverride(MudPhysicalMaterial);
		}
	}

	if (MudOverlapBox != nullptr)
	{
		const float OverlapHalfHeight = 120.0f;
		MudOverlapBox->SetBoxExtent(FVector(0.5f * ZoneSizeCm.X, 0.5f * ZoneSizeCm.Y, OverlapHalfHeight));
		MudOverlapBox->SetRelativeLocation(FVector(0.0f, 0.0f, OverlapHalfHeight));
	}
}
