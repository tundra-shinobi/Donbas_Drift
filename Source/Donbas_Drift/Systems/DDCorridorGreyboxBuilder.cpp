// Copyright Donbass Drift Team. All Rights Reserved.

#include "Systems/DDCorridorGreyboxBuilder.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Core/DDTypes.h"
#include "Donbas_Drift.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/SkyLight.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "Materials/MaterialInterface.h"
#include "Math/RotationMatrix.h"
#include "Misc/PackageName.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Systems/DDZoneTriggerVolume.h"
#include "Vehicles/DDMudZoneActor.h"
#include "Vehicles/DDVehicleBuchanka.h"
#include "Vehicles/DDVehicleKamAZ.h"

namespace
{
	const FName GGeneratedActorTag(TEXT("DDGeneratedGreybox"));
	const FName GFolderTerrain(TEXT("00_Terrain_1x1km"));
	const FName GFolderSector1(TEXT("01_Sector1_Garrison"));
	const FName GFolderSector2(TEXT("02_Sector2_DeathRoad_Village"));
	const FName GFolderSector3(TEXT("03_Sector3_GreyZone_Ruins"));
	const FName GFolderZones(TEXT("04_Zones_And_Spawns"));
	const FName GFolderAtmosphere(TEXT("05_Atmosphere"));

	void TagAndOrganizeActor(AActor* Actor, const FString& Label, const FName& FolderPath)
	{
		if (Actor == nullptr)
		{
			return;
		}

		Actor->Tags.AddUnique(GGeneratedActorTag);

#if WITH_EDITOR
		if (!Label.IsEmpty())
		{
			Actor->SetActorLabel(Label, false);
		}
		if (!FolderPath.IsNone())
		{
			Actor->SetFolderPath(FolderPath);
		}
#else
		(void)Label;
		(void)FolderPath;
#endif
	}
}

ADDCorridorGreyboxBuilder::ADDCorridorGreyboxBuilder()
{
	PrimaryActorTick.bCanEverTick = false;
	bIsEditorOnlyActor = true;

	USceneComponent* SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);
}

void ADDCorridorGreyboxBuilder::RebuildCorridorBlockout()
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}

	FLoadedGreyboxAssets Assets;
	if (!LoadGreyboxAssets(Assets))
	{
		UE_LOG(LogDonbassDrift, Error, TEXT("ADDCorridorGreyboxBuilder: Failed to load base cube mesh."));
		return;
	}

	ClearCorridorBlockout();

	BuildAtmosphereAndLighting();
	BuildTerrainAndCellarCutout(Assets);
	BuildZoneVolumesAndSpawns();
	BuildSector1Garrison(Assets);
	BuildSector2DeathRoadAndVillage(Assets);
	BuildSector3GreyZoneAndRuins(Assets);

	World->MarkPackageDirty();

	UE_LOG(
		LogDonbassDrift,
		Display,
		TEXT("ADDCorridorGreyboxBuilder: Successfully built 1x1-km 'Der Korridor' greybox (3 sectors, 4x4m grid, %.0f cm crouch cover)."),
		Sector3CrouchCoverHeightCm
	);
}

void ADDCorridorGreyboxBuilder::ClearCorridorBlockout()
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}

	TArray<AActor*> ActorsToDestroy;
	for (TActorIterator<AActor> It(World); It; ++It)
	{
		AActor* Candidate = *It;
		if (Candidate != nullptr && Candidate != this && Candidate->ActorHasTag(GGeneratedActorTag))
		{
			ActorsToDestroy.Add(Candidate);
		}
	}

	for (AActor* Actor : ActorsToDestroy)
	{
		World->DestroyActor(Actor);
	}
}

bool ADDCorridorGreyboxBuilder::LoadGreyboxAssets(FLoadedGreyboxAssets& OutAssets) const
{
	OutAssets.CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/LevelPrototyping/Meshes/SM_Cube.SM_Cube"));
	if (OutAssets.CubeMesh == nullptr)
	{
		OutAssets.CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	}

	OutAssets.CylinderMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/LevelPrototyping/Meshes/SM_Cylinder.SM_Cylinder"));
	if (OutAssets.CylinderMesh == nullptr)
	{
		OutAssets.CylinderMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	}

	OutAssets.MatGroundLight = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/LevelPrototyping/Materials/MI_PrototypeGrid_Gray.MI_PrototypeGrid_Gray")
	);
	OutAssets.MatStructureGray = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/LevelPrototyping/Materials/MI_PrototypeGrid_Gray_02.MI_PrototypeGrid_Gray_02")
	);
	OutAssets.MatRoadDark = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/LevelPrototyping/Materials/MI_PrototypeGrid_TopDark.MI_PrototypeGrid_TopDark")
	);

	if (FPackageName::DoesPackageExist(TEXT("/Game/Data/Physics/PM_DDAsphalt")))
	{
		OutAssets.PhysMatAsphalt = LoadObject<UPhysicalMaterial>(nullptr, TEXT("/Game/Data/Physics/PM_DDAsphalt.PM_DDAsphalt"));
	}
	if (FPackageName::DoesPackageExist(TEXT("/Game/Data/Physics/PM_DDMud")))
	{
		OutAssets.PhysMatMud = LoadObject<UPhysicalMaterial>(nullptr, TEXT("/Game/Data/Physics/PM_DDMud.PM_DDMud"));
	}

	return OutAssets.CubeMesh != nullptr;
}

AActor* ADDCorridorGreyboxBuilder::SpawnBoxCentered(
	const FVector& CenterCm,
	const FVector& SizeCm,
	const FRotator& Rotation,
	UStaticMesh* Mesh,
	UMaterialInterface* Material,
	const FString& Label,
	const FName& InFolderPath)
{
	UWorld* World = GetWorld();
	if (World == nullptr || Mesh == nullptr)
	{
		return nullptr;
	}

	const FBox LocalBounds = Mesh->GetBoundingBox();
	const FVector LocalSize = LocalBounds.GetSize();
	const FVector SafeLocalSize(
		FMath::Max(LocalSize.X, 1.0f),
		FMath::Max(LocalSize.Y, 1.0f),
		FMath::Max(LocalSize.Z, 1.0f)
	);
	const FVector LocalCenter = LocalBounds.GetCenter();

	const FVector Scale3D(
		SizeCm.X / SafeLocalSize.X,
		SizeCm.Y / SafeLocalSize.Y,
		SizeCm.Z / SafeLocalSize.Z
	);

	const FQuat Quat = Rotation.Quaternion();
	const FVector SpawnLocation = CenterCm - Quat.RotateVector(LocalCenter * Scale3D);
	const FTransform SpawnTransform(Quat, SpawnLocation, Scale3D);

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AStaticMeshActor* MeshActor = World->SpawnActor<AStaticMeshActor>(
		AStaticMeshActor::StaticClass(),
		SpawnTransform,
		SpawnParams
	);
	if (MeshActor == nullptr)
	{
		return nullptr;
	}

	UStaticMeshComponent* MeshComp = MeshActor->GetStaticMeshComponent();
	if (MeshComp != nullptr)
	{
		MeshComp->SetMobility(EComponentMobility::Movable);
		MeshComp->SetStaticMesh(Mesh);
		if (Material != nullptr)
		{
			const int32 NumMats = FMath::Max(1, MeshComp->GetNumMaterials());
			for (int32 MatIdx = 0; MatIdx < NumMats; ++MatIdx)
			{
				MeshComp->SetMaterial(MatIdx, Material);
			}
		}
		if (FPackageName::DoesPackageExist(TEXT("/Game/Data/Physics/PM_DDAsphalt")))
		{
			if (UPhysicalMaterial* AsphaltPM = LoadObject<UPhysicalMaterial>(nullptr, TEXT("/Game/Data/Physics/PM_DDAsphalt.PM_DDAsphalt")))
			{
				MeshComp->SetPhysMaterialOverride(AsphaltPM);
			}
		}
		MeshComp->SetMobility(EComponentMobility::Static);
	}

	TagAndOrganizeActor(MeshActor, Label, InFolderPath);
	return MeshActor;
}

AActor* ADDCorridorGreyboxBuilder::SpawnBoxOnGround(
	const float CenterXCm,
	const float CenterYCm,
	const float BaseZCm,
	const float SizeXCm,
	const float SizeYCm,
	const float HeightZCm,
	UStaticMesh* Mesh,
	UMaterialInterface* Material,
	const FString& Label,
	const FName& InFolderPath,
	const FRotator& Rotation)
{
	const FVector Center(CenterXCm, CenterYCm, BaseZCm + 0.5f * HeightZCm);
	const FVector Size(SizeXCm, SizeYCm, HeightZCm);
	return SpawnBoxCentered(Center, Size, Rotation, Mesh, Material, Label, InFolderPath);
}

void ADDCorridorGreyboxBuilder::SpawnWalkableBuilding(
	const float CenterXCm,
	const float CenterYCm,
	const float BaseZCm,
	const float SizeXCm,
	const float SizeYCm,
	const float WallHeightCm,
	const float DoorWidthCm,
	const float DoorHeightCm,
	const bool bDoorOnXFace,
	const bool bThroughOpeningBothSides,
	const bool bIncludeRoof,
	const FLoadedGreyboxAssets& Assets,
	const FString& BaseLabel,
	const FName& InFolderPath)
{
	constexpr float WallThickness = 32.0f;
	constexpr float RoofThickness = 32.0f;

	// Bodenplatte buendig (2 cm) fuer klaren visuellen Innenraum ohne Stolperkante
	SpawnBoxOnGround(
		CenterXCm,
		CenterYCm,
		BaseZCm,
		SizeXCm,
		SizeYCm,
		2.0f,
		Assets.CubeMesh,
		Assets.MatRoadDark,
		BaseLabel + TEXT("_Floor"),
		InFolderPath
	);

	auto BuildWallWithDoor = [&](const float WallCenterX, const float WallCenterY, const float SpanLength, const bool bSpanAlongY, const FString& Suffix)
	{
		const float ClampedDoorW = FMath::Clamp(DoorWidthCm, 120.0f, SpanLength - 80.0f);
		const float ClampedDoorH = FMath::Clamp(DoorHeightCm, 200.0f, WallHeightCm);
		const float SideSegmentLen = 0.5f * (SpanLength - ClampedDoorW);
		const float SideOffset = 0.5f * (ClampedDoorW + SideSegmentLen);

		if (SideSegmentLen > 5.0f)
		{
			if (bSpanAlongY)
			{
				SpawnBoxOnGround(WallCenterX, WallCenterY - SideOffset, BaseZCm, WallThickness, SideSegmentLen, WallHeightCm, Assets.CubeMesh, Assets.MatStructureGray, BaseLabel + Suffix + TEXT("_L"), InFolderPath);
				SpawnBoxOnGround(WallCenterX, WallCenterY + SideOffset, BaseZCm, WallThickness, SideSegmentLen, WallHeightCm, Assets.CubeMesh, Assets.MatStructureGray, BaseLabel + Suffix + TEXT("_R"), InFolderPath);
			}
			else
			{
				SpawnBoxOnGround(WallCenterX - SideOffset, WallCenterY, BaseZCm, SideSegmentLen, WallThickness, WallHeightCm, Assets.CubeMesh, Assets.MatStructureGray, BaseLabel + Suffix + TEXT("_L"), InFolderPath);
				SpawnBoxOnGround(WallCenterX + SideOffset, WallCenterY, BaseZCm, SideSegmentLen, WallThickness, WallHeightCm, Assets.CubeMesh, Assets.MatStructureGray, BaseLabel + Suffix + TEXT("_R"), InFolderPath);
			}
		}

		const float LintelHeight = WallHeightCm - ClampedDoorH;
		if (LintelHeight > 5.0f)
		{
			if (bSpanAlongY)
			{
				SpawnBoxOnGround(WallCenterX, WallCenterY, BaseZCm + ClampedDoorH, WallThickness, ClampedDoorW, LintelHeight, Assets.CubeMesh, Assets.MatStructureGray, BaseLabel + Suffix + TEXT("_Lintel"), InFolderPath);
			}
			else
			{
				SpawnBoxOnGround(WallCenterX, WallCenterY, BaseZCm + ClampedDoorH, ClampedDoorW, WallThickness, LintelHeight, Assets.CubeMesh, Assets.MatStructureGray, BaseLabel + Suffix + TEXT("_Lintel"), InFolderPath);
			}
		}
	};

	const float HalfX = 0.5f * SizeXCm - 0.5f * WallThickness;
	const float HalfY = 0.5f * SizeYCm - 0.5f * WallThickness;

	if (bDoorOnXFace)
	{
		// Westwand (-X) hat Tueroeffnung
		BuildWallWithDoor(CenterXCm - HalfX, CenterYCm, SizeYCm, true, TEXT("_WallWest"));
		if (bThroughOpeningBothSides)
		{
			BuildWallWithDoor(CenterXCm + HalfX, CenterYCm, SizeYCm, true, TEXT("_WallEast"));
		}
		else
		{
			SpawnBoxOnGround(CenterXCm + HalfX, CenterYCm, BaseZCm, WallThickness, SizeYCm, WallHeightCm, Assets.CubeMesh, Assets.MatStructureGray, BaseLabel + TEXT("_WallEast"), InFolderPath);
		}
		SpawnBoxOnGround(CenterXCm, CenterYCm - HalfY, BaseZCm, SizeXCm, WallThickness, WallHeightCm, Assets.CubeMesh, Assets.MatStructureGray, BaseLabel + TEXT("_WallSouth"), InFolderPath);
		SpawnBoxOnGround(CenterXCm, CenterYCm + HalfY, BaseZCm, SizeXCm, WallThickness, WallHeightCm, Assets.CubeMesh, Assets.MatStructureGray, BaseLabel + TEXT("_WallNorth"), InFolderPath);
	}
	else
	{
		// Suedwand (-Y) hat Tueroeffnung (zeigt zur Strasse / zum Hof)
		BuildWallWithDoor(CenterXCm, CenterYCm - HalfY, SizeXCm, false, TEXT("_WallSouth"));
		if (bThroughOpeningBothSides)
		{
			BuildWallWithDoor(CenterXCm, CenterYCm + HalfY, SizeXCm, false, TEXT("_WallNorth"));
		}
		else
		{
			SpawnBoxOnGround(CenterXCm, CenterYCm + HalfY, BaseZCm, SizeXCm, WallThickness, WallHeightCm, Assets.CubeMesh, Assets.MatStructureGray, BaseLabel + TEXT("_WallNorth"), InFolderPath);
		}
		SpawnBoxOnGround(CenterXCm - HalfX, CenterYCm, BaseZCm, WallThickness, SizeYCm, WallHeightCm, Assets.CubeMesh, Assets.MatStructureGray, BaseLabel + TEXT("_WallWest"), InFolderPath);
		SpawnBoxOnGround(CenterXCm + HalfX, CenterYCm, BaseZCm, WallThickness, SizeYCm, WallHeightCm, Assets.CubeMesh, Assets.MatStructureGray, BaseLabel + TEXT("_WallEast"), InFolderPath);
	}

	if (bIncludeRoof)
	{
		SpawnBoxOnGround(
			CenterXCm,
			CenterYCm,
			BaseZCm + WallHeightCm,
			SizeXCm,
			SizeYCm,
			RoofThickness,
			Assets.CubeMesh,
			Assets.MatStructureGray,
			BaseLabel + TEXT("_Roof"),
			InFolderPath
		);
	}
}

void ADDCorridorGreyboxBuilder::BuildAtmosphereAndLighting()
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// Kuehles Ostblock-Morgenlicht (Variante B Schieferblau-Atmosphere)
	if (ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(
		FVector(0.0f, 0.0f, 5000.0f),
		FRotator(-34.0f, 132.0f, 0.0f),
		SpawnParams))
	{
		if (UDirectionalLightComponent* LightComp = Cast<UDirectionalLightComponent>(Sun->GetLightComponent()))
		{
			LightComp->SetMobility(EComponentMobility::Movable);
			LightComp->SetIntensity(4.5f);
			LightComp->SetLightColor(FLinearColor(0.88f, 0.90f, 0.93f));
		}
		TagAndOrganizeActor(Sun, TEXT("Light_MorningSun"), GFolderAtmosphere);
	}

	if (ASkyAtmosphere* SkyAtmo = World->SpawnActor<ASkyAtmosphere>(FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams))
	{
		TagAndOrganizeActor(SkyAtmo, TEXT("SkyAtmosphere_Corridor"), GFolderAtmosphere);
	}

	if (ASkyLight* Sky = World->SpawnActor<ASkyLight>(FVector(0.0f, 0.0f, 2000.0f), FRotator::ZeroRotator, SpawnParams))
	{
		if (USkyLightComponent* SkyComp = Sky->GetLightComponent())
		{
			SkyComp->SetMobility(EComponentMobility::Movable);
			SkyComp->bRealTimeCapture = true;
			SkyComp->SetIntensity(1.1f);
		}
		TagAndOrganizeActor(Sky, TEXT("SkyLight_Corridor"), GFolderAtmosphere);
	}

	if (AExponentialHeightFog* Fog = World->SpawnActor<AExponentialHeightFog>(FVector(0.0f, 0.0f, 200.0f), FRotator::ZeroRotator, SpawnParams))
	{
		if (UExponentialHeightFogComponent* FogComp = Fog->GetComponent())
		{
			FogComp->SetFogDensity(0.012f);
			// Schieferblau #43525D
			FogComp->SetFogInscatteringColor(FLinearColor(0.056f, 0.084f, 0.109f));
		}
		TagAndOrganizeActor(Fog, TEXT("HeightFog_Schieferblau"), GFolderAtmosphere);
	}
}

void ADDCorridorGreyboxBuilder::BuildTerrainAndCellarCutout(const FLoadedGreyboxAssets& Assets)
{
	// 1x1 km Gesamtflaeche: X in [-50000, +50000], Y in [-50000, +50000] (1000m x 1000m).
	// Aussparung fuer das unterirdische Keller-Versteck in Sektor 2:
	// Cutout X in [+5600, +6800] (12m), Y in [+5200, +7200] (20m: 12m Rampe + 8m Kellerbunker).
	constexpr float WorldMin = -50000.0f;
	constexpr float WorldMax = 50000.0f;
	constexpr float CutMinX = 5600.0f;
	constexpr float CutMaxX = 6800.0f;
	constexpr float CutMinY = 5200.0f;
	constexpr float CutMaxY = 7200.0f;
	constexpr float SlabThickness = 400.0f;

	auto SpawnGroundRect = [&](const float MinX, const float MaxX, const float MinY, const float MaxY, const FString& Name)
	{
		const float CX = 0.5f * (MinX + MaxX);
		const float CY = 0.5f * (MinY + MaxY);
		const float SX = MaxX - MinX;
		const float SY = MaxY - MinY;
		SpawnBoxCentered(
			FVector(CX, CY, -0.5f * SlabThickness),
			FVector(SX, SY, SlabThickness),
			FRotator::ZeroRotator,
			Assets.CubeMesh,
			Assets.MatGroundLight,
			Name,
			GFolderTerrain
		);
	};

	// 4 nahtlose Rechtecke rund um den Kellereingang
	SpawnGroundRect(WorldMin, CutMinX, WorldMin, WorldMax, TEXT("Terrain_1km_WestSection"));
	SpawnGroundRect(CutMaxX, WorldMax, WorldMin, WorldMax, TEXT("Terrain_1km_EastSection"));
	SpawnGroundRect(CutMinX, CutMaxX, WorldMin, CutMinY, TEXT("Terrain_1km_CenterSouth"));
	SpawnGroundRect(CutMinX, CutMaxX, CutMaxY, WorldMax, TEXT("Terrain_1km_CenterNorth"));
}

void ADDCorridorGreyboxBuilder::BuildZoneVolumesAndSpawns()
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	auto CreateZoneVolume = [&](
		const EDDCorridorZone ZoneType,
		const FVector& CenterCm,
		const FVector& ExtentCm,
		const int32 Priority,
		const FColor& WireColor)
	{
		const FName CanonicalName = DDZones::GetCanonicalZoneName(ZoneType);
		FActorSpawnParameters ZoneParams = SpawnParams;
		ZoneParams.Name = CanonicalName;
		ZoneParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;

		if (ADDZoneTriggerVolume* ZoneActor = World->SpawnActor<ADDZoneTriggerVolume>(CenterCm, FRotator::ZeroRotator, ZoneParams))
		{
			ZoneActor->ConfigureZone(ZoneType, ExtentCm, Priority, WireColor);
			TagAndOrganizeActor(ZoneActor, CanonicalName.ToString(), GFolderZones);
		}
	};

	// Sektor 1: Zone_Garrison (X: -500m .. -300m, Y: -500m .. +500m)
	CreateZoneVolume(
		EDDCorridorZone::Zone_Garrison,
		FVector(-40000.0f, 0.0f, 1500.0f),
		FVector(10000.0f, 50000.0f, 2500.0f),
		10,
		FColor(75, 84, 59, 255) // Olivgruen #4B543B
	);

	// Sektor 2: Zone_DeathRoad (X: -300m .. +300m -> exakt 600m, Y: -500m .. +500m, inkl. Keller bis Z=-10m)
	CreateZoneVolume(
		EDDCorridorZone::Zone_DeathRoad,
		FVector(0.0f, 0.0f, 1500.0f),
		FVector(30000.0f, 50000.0f, 2500.0f),
		20,
		FColor(122, 66, 40, 255) // Rostbraun #7A4228
	);

	// Sektor 3: Zone_GreyZone (X: +300m .. +500m, Y: -500m .. +500m)
	CreateZoneVolume(
		EDDCorridorZone::Zone_GreyZone,
		FVector(40000.0f, 0.0f, 1500.0f),
		FVector(10000.0f, 50000.0f, 2500.0f),
		30,
		FColor(67, 82, 93, 255) // Schieferblau #43525D
	);

	// Spieler-Startpunkt auf dem Kasernenhof (Morgenappell-Platz vor Baracke & Einsatzliste)
	if (APlayerStart* Start = World->SpawnActor<APlayerStart>(
		FVector(-38400.0f, 0.0f, 105.0f),
		FRotator(0.0f, 0.0f, 0.0f),
		SpawnParams))
	{
		TagAndOrganizeActor(Start, TEXT("PlayerStart_GarrisonRollCall"), GFolderZones);
	}
}

void ADDCorridorGreyboxBuilder::BuildSector1Garrison(const FLoadedGreyboxAssets& Assets)
{
	// Kasernenhof: X in [-436m, -308m] (128m), Y in [-56m, +56m] (112m) - striktes 4x4m-Raster
	SpawnBoxOnGround(-37200.0f, 0.0f, 0.0f, 12800.0f, 11200.0f, 2.0f, Assets.CubeMesh, Assets.MatRoadDark, TEXT("S1_GarrisonYard_Asphalt"), GFolderSector1);

	// Umfassungsmauer (3,2m hoch) mit 12m breiter LKW-Ausfahrt im Norden (X = -308m, Y in [-6m, +6m])
	constexpr float FenceH = 320.0f;
	constexpr float FenceT = 40.0f;
	SpawnBoxOnGround(-43600.0f, 0.0f, 0.0f, FenceT, 11200.0f, FenceH, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S1_PerimeterWall_South"), GFolderSector1);
	SpawnBoxOnGround(-37200.0f, -5600.0f, 0.0f, 12800.0f, FenceT, FenceH, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S1_PerimeterWall_West"), GFolderSector1);
	SpawnBoxOnGround(-37200.0f, 5600.0f, 0.0f, 12800.0f, FenceT, FenceH, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S1_PerimeterWall_East"), GFolderSector1);
	SpawnBoxOnGround(-30800.0f, -3100.0f, 0.0f, FenceT, 5000.0f, FenceH, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S1_PerimeterWall_NorthWest"), GFolderSector1);
	SpawnBoxOnGround(-30800.0f, 3100.0f, 0.0f, FenceT, 5000.0f, FenceH, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S1_PerimeterWall_NorthEast"), GFolderSector1);

	// 1. Baracke ("KAZARMA", 24m x 16m x 4m) + Major-Buero + Einsatzlisten-Brett
	// Eingang zeigt nach +Y (Richtung Appellplatz Y=0), daher Durchgangstuer aktiviert
	SpawnWalkableBuilding(
		-40400.0f,
		-3600.0f,
		0.0f,
		2400.0f,
		1600.0f,
		StandardWallHeightCm,
		240.0f,
		260.0f,
		false,
		true,
		true,
		Assets,
		TEXT("S1_Barracks_Main"),
		GFolderSector1
	);

	// Major "Der Buchhalter" Schreibtisch im Ostteil der Baracke (M2-02)
	SpawnBoxOnGround(-39600.0f, -3600.0f, 2.0f, 120.0f, 220.0f, 80.0f, Assets.CubeMesh, Assets.MatGroundLight, TEXT("S1_MajorDesk_BriberyTable"), GFolderSector1);

	// Hoelzernes Aushangbrett fuer die Einsatzliste direkt vor der Baracke am Appellplatz (M2-01)
	SpawnBoxOnGround(-39600.0f, -2600.0f, 0.0f, 240.0f, 24.0f, 220.0f, Assets.CubeMesh, Assets.MatGroundLight, TEXT("S1_DeploymentRoster_Board"), GFolderSector1);

	// 2. Ueberdachtes Dieseltank-Depot (24m x 16m, 4,8m lichte Durchfahrtshoehe fuer KamAZ-6x6)
	constexpr float CanopyH = 480.0f;
	SpawnBoxOnGround(-39600.0f, 3200.0f, CanopyH, 2400.0f, 1600.0f, 32.0f, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S1_FuelDepot_CanopyRoof"), GFolderSector1);
	for (const float PillarX : { -40700.0f, -39600.0f, -38500.0f })
	{
		for (const float PillarY : { 2450.0f, 3950.0f })
		{
			SpawnBoxOnGround(PillarX, PillarY, 0.0f, 40.0f, 40.0f, CanopyH, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S1_FuelDepot_Pillar"), GFolderSector1);
		}
	}
	// Zwei liegende Dieseltank-Zylinder (je 6m lang, 2m Durchmesser)
	SpawnBoxCentered(
		FVector(-39600.0f, 3600.0f, 140.0f),
		FVector(200.0f, 200.0f, 600.0f),
		FRotator(90.0f, 0.0f, 0.0f),
		Assets.CylinderMesh != nullptr ? Assets.CylinderMesh : Assets.CubeMesh,
		Assets.MatGroundLight,
		TEXT("S1_FuelDepot_DieselTank_A"),
		GFolderSector1
	);
	SpawnBoxCentered(
		FVector(-39600.0f, 2850.0f, 140.0f),
		FVector(200.0f, 200.0f, 600.0f),
		FRotator(90.0f, 0.0f, 0.0f),
		Assets.CylinderMesh != nullptr ? Assets.CylinderMesh : Assets.CubeMesh,
		Assets.MatGroundLight,
		TEXT("S1_FuelDepot_DieselTank_B"),
		GFolderSector1
	);

	// LKW- & Buchanka-Stellplatz vor dem Depot (M1-04 Chaos Vehicles)
	SpawnBoxOnGround(-36000.0f, 3200.0f, 0.0f, 1600.0f, 1600.0f, 4.0f, Assets.CubeMesh, Assets.MatGroundLight, TEXT("S1_VehicleMotorPool_Pad"), GFolderSector1);

	// M1-04 Fahrbare Chaos-Vehicles im Kasernen-Fuhrpark:
	// 1) Freie UAZ-452 "Buchanka" (agiler 4x4)
	// 2) Schwerer KamAZ-6x6 Logistik-LKW vor dem Dieseltank-Depot (6x6 Dreiachser)
	// 3) Zweite Buchanka dicht an der Westmauer fuer den M1-03/M1-04 Tuer-Hindernis-Ausstiegstest
	if (UWorld* World = GetWorld())
	{
		FActorSpawnParameters VehicleSpawnParams;
		VehicleSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		const float BuchankaRootZ = GetDefault<ADDVehicleBuchanka>()->GetSpawnRootHeightAboveGroundCm();
		const float KamAZRootZ = GetDefault<ADDVehicleKamAZ>()->GetSpawnRootHeightAboveGroundCm();

		if (ADDVehicleBuchanka* MotorPoolBuchanka = World->SpawnActor<ADDVehicleBuchanka>(
			FVector(-36200.0f, 1600.0f, 4.0f + BuchankaRootZ),
			FRotator(0.0f, 0.0f, 0.0f),
			VehicleSpawnParams))
		{
			TagAndOrganizeActor(MotorPoolBuchanka, TEXT("S1_Buchanka_MotorPool_4x4"), GFolderSector1);
		}

		if (ADDVehicleKamAZ* DepotKamAZ = World->SpawnActor<ADDVehicleKamAZ>(
			FVector(-35800.0f, 3200.0f, 6.0f + KamAZRootZ),
			FRotator(0.0f, 0.0f, 0.0f),
			VehicleSpawnParams))
		{
			TagAndOrganizeActor(DepotKamAZ, TEXT("S1_KamAZ6x6_DepotLogistics"), GFolderSector1);
		}

		if (ADDVehicleBuchanka* WallBlockedBuchanka = World->SpawnActor<ADDVehicleBuchanka>(
			FVector(-36800.0f, -5445.0f, 4.0f + BuchankaRootZ),
			FRotator(0.0f, 0.0f, 0.0f),
			VehicleSpawnParams))
		{
			TagAndOrganizeActor(WallBlockedBuchanka, TEXT("S1_Buchanka_WallBlockedDoorTest"), GFolderSector1);
		}
	}

	// 3. Feldlazarett-Container ("Doktor" & 300er-Respawn, 12m x 8m x 4m, begehbar)
	SpawnWalkableBuilding(
		-34800.0f,
		-3200.0f,
		0.0f,
		1200.0f,
		800.0f,
		StandardWallHeightCm,
		220.0f,
		250.0f,
		false,
		true,
		true,
		Assets,
		TEXT("S1_FieldHospital_Container"),
		GFolderSector1
	);
	SpawnBoxOnGround(-35100.0f, -3200.0f, 2.0f, 210.0f, 90.0f, 75.0f, Assets.CubeMesh, Assets.MatGroundLight, TEXT("S1_FieldHospital_Cot300Spawn"), GFolderSector1);

	// 4. Bewachtes Haupttor mit Wachturm (8m hoch) & geoeffneter Schranke (12m breite Ausfahrt)
	SpawnWalkableBuilding(-31600.0f, -1000.0f, 0.0f, 400.0f, 400.0f, 320.0f, 140.0f, 220.0f, true, true, true, Assets, TEXT("S1_Gate_GuardBooth"), GFolderSector1);
	SpawnBoxOnGround(-31600.0f, -1500.0f, 0.0f, 400.0f, 400.0f, 640.0f, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S1_Gate_WatchtowerBase"), GFolderSector1);
	SpawnBoxOnGround(-31600.0f, -1500.0f, 640.0f, 480.0f, 480.0f, 120.0f, Assets.CubeMesh, Assets.MatGroundLight, TEXT("S1_Gate_WatchtowerPlatform"), GFolderSector1);
	// Hochgeklappter Schrankenbalken (laesst die gesamte 12m-Torbreite frei befahrbar)
	SpawnBoxCentered(
		FVector(-30800.0f, -450.0f, 420.0f),
		FVector(20.0f, 600.0f, 20.0f),
		FRotator(0.0f, 0.0f, 55.0f),
		Assets.CubeMesh,
		Assets.MatGroundLight,
		TEXT("S1_Gate_OpenBarrierArm"),
		GFolderSector1
	);
}

void ADDCorridorGreyboxBuilder::BuildSector2DeathRoadAndVillage(const FLoadedGreyboxAssets& Assets)
{
	// 1. 600m-"Todesstrasse" (X: -308m .. +308m, 8m Asphaltspur + je 2m Seitenstreifen = 12m Trasse)
	SpawnBoxOnGround(0.0f, 0.0f, 0.0f, 61600.0f, 800.0f, 3.0f, Assets.CubeMesh, Assets.MatRoadDark, TEXT("S2_DeathRoad_Asphalt600m"), GFolderSector2);
	SpawnBoxOnGround(0.0f, -500.0f, 0.0f, 61600.0f, 200.0f, 1.5f, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S2_DeathRoad_ShoulderWest"), GFolderSector2);
	SpawnBoxOnGround(0.0f, 500.0f, 0.0f, 61600.0f, 200.0f, 1.5f, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S2_DeathRoad_ShoulderEast"), GFolderSector2);

	// Anti-Drohnen-Netz-Masten alle 48m entlang der Strasse (5,4m lichte Durchfahrtshoehe fuer LKW)
	int32 ArchIdx = 0;
	for (float ArchX = -26400.0f; ArchX <= 26400.0f; ArchX += 4800.0f)
	{
		++ArchIdx;
		const FString Prefix = FString::Printf(TEXT("S2_NetPole_%02d"), ArchIdx);
		SpawnBoxOnGround(ArchX, -640.0f, 0.0f, 28.0f, 28.0f, 600.0f, Assets.CubeMesh, Assets.MatStructureGray, Prefix + TEXT("_W"), GFolderSector2);
		SpawnBoxOnGround(ArchX, 640.0f, 0.0f, 28.0f, 28.0f, 600.0f, Assets.CubeMesh, Assets.MatStructureGray, Prefix + TEXT("_E"), GFolderSector2);
		// Angedeutete Netz-Ueberhangstreifen in 5,6m Hoehe
		SpawnBoxOnGround(ArchX, 0.0f, 560.0f, 320.0f, 1280.0f, 12.0f, Assets.CubeMesh, Assets.MatGroundLight, Prefix + TEXT("_OverheadNet"), GFolderSector2);
	}

	// Ausgebrannte KamAZ-/PKW-Wracks am Strassenrand (mind. 5,6m freie Slalom-Breite garantiert)
	struct FWreckSpec
	{
		float X;
		float Y;
		float Yaw;
		FVector Size;
		const TCHAR* Name;
	};
	const TArray<FWreckSpec> Wrecks = {
		{ -23200.0f, -420.0f, 12.0f,  FVector(760.0f, 250.0f, 280.0f), TEXT("S2_Wreck_KamAZ_01") },
		{ -17600.0f,  430.0f, -15.0f, FVector(450.0f, 190.0f, 150.0f), TEXT("S2_Wreck_Sedan_02") },
		{ -10400.0f, -440.0f, 8.0f,   FVector(760.0f, 250.0f, 280.0f), TEXT("S2_Wreck_KamAZ_03") },
		{   2800.0f,  440.0f, -10.0f, FVector(740.0f, 250.0f, 270.0f), TEXT("S2_Wreck_Ural_04") },
		{  14400.0f, -410.0f, 18.0f,  FVector(620.0f, 260.0f, 220.0f), TEXT("S2_Wreck_BTR_05") },
		{  22400.0f,  430.0f, -14.0f, FVector(760.0f, 250.0f, 280.0f), TEXT("S2_Wreck_KamAZ_06") }
	};
	for (const FWreckSpec& Wreck : Wrecks)
	{
		SpawnBoxOnGround(
			Wreck.X,
			Wreck.Y,
			0.0f,
			Wreck.Size.X,
			Wreck.Size.Y,
			Wreck.Size.Z,
			Assets.CubeMesh,
			Assets.MatStructureGray,
			Wreck.Name,
			GFolderSector2,
			FRotator(0.0f, Wreck.Yaw, 0.0f)
		);
	}

	// 2. MP-Checkpoint (X: -56m .. -32m) - versetzte Sandsack-Schikane mit 20m Laengsabstand & >5,4m Durchfahrtsbreite
	SpawnBoxOnGround(-5400.0f, -260.0f, 0.0f, 160.0f, 360.0f, 130.0f, Assets.CubeMesh, Assets.MatGroundLight, TEXT("S2_MPCheckpoint_ChicaneWest"), GFolderSector2);
	SpawnBoxOnGround(-3400.0f, 260.0f, 0.0f, 160.0f, 360.0f, 130.0f, Assets.CubeMesh, Assets.MatGroundLight, TEXT("S2_MPCheckpoint_ChicaneEast"), GFolderSector2);
	SpawnWalkableBuilding(-4400.0f, -1000.0f, 0.0f, 400.0f, 400.0f, 320.0f, 160.0f, 230.0f, false, true, true, Assets, TEXT("S2_MPCheckpoint_GuardHut"), GFolderSector2);

	// 3. Zivil-Dorf (oestlich der Todesstrasse, Y: +20m .. +120m) + Feldwege & Schmuggel-Abzweig
	// Zwei 8m breite Quer-Zufahrten von der Todesstrasse ins Dorf + Dorfstrasse + Schmuggel-Hinterweg
	SpawnBoxOnGround(-13600.0f, 2000.0f, 0.0f, 800.0f, 3200.0f, 2.0f, Assets.CubeMesh, Assets.MatRoadDark, TEXT("S2_VillageRoad_SouthAccess"), GFolderSector2);
	SpawnBoxOnGround(11200.0f, 2800.0f, 0.0f, 800.0f, 4800.0f, 2.0f, Assets.CubeMesh, Assets.MatRoadDark, TEXT("S2_VillageRoad_NorthGarageAccess"), GFolderSector2);
	SpawnBoxOnGround(0.0f, 3600.0f, 0.0f, 28800.0f, 800.0f, 2.0f, Assets.CubeMesh, Assets.MatRoadDark, TEXT("S2_VillageRoad_MainLane"), GFolderSector2);
	SpawnBoxOnGround(0.0f, 9600.0f, 0.0f, 28800.0f, 800.0f, 2.0f, Assets.CubeMesh, Assets.MatRoadDark, TEXT("S2_SmugglerDetour_BackTrack"), GFolderSector2);

	// 6 begehbare Dorfhaeuser im 4x4m-Raster (mit echten Daechern gegen FPV-Drohnen)
	struct FHouseSpec
	{
		float X;
		float Y;
		float SizeX;
		float SizeY;
		const TCHAR* Label;
	};
	const TArray<FHouseSpec> Houses = {
		{ -11200.0f, 2200.0f, 1200.0f,  800.0f, TEXT("S2_VillageHouse_01") },
		{  -5600.0f, 2200.0f,  800.0f,  800.0f, TEXT("S2_VillageHouse_02") },
		{   1600.0f, 2200.0f, 1200.0f,  800.0f, TEXT("S2_VillageHouse_03") },
		{  -8800.0f, 5200.0f, 1200.0f,  800.0f, TEXT("S2_VillageHouse_04") },
		{  -2400.0f, 5200.0f,  800.0f, 1200.0f, TEXT("S2_VillageHouse_05") },
		{   4400.0f, 4800.0f, 1200.0f,  800.0f, TEXT("S2_VillageHouse_06_NearCellar") }
	};
	for (const FHouseSpec& House : Houses)
	{
		SpawnWalkableBuilding(
			House.X,
			House.Y,
			0.0f,
			House.SizeX,
			House.SizeY,
			StandardWallHeightCm,
			200.0f,
			250.0f,
			false,
			true,
			true,
			Assets,
			House.Label,
			GFolderSector2
		);
	}

	// Modulare 4m-Holzzaun-Segmente entlang des Dorfrands (mit breiten Hof-Durchgaengen)
	for (int32 FenceIdx = 0; FenceIdx < 8; ++FenceIdx)
	{
		const float FenceX = -10400.0f + static_cast<float>(FenceIdx) * 3200.0f;
		SpawnBoxOnGround(FenceX, 1400.0f, 0.0f, 1600.0f, 20.0f, 140.0f, Assets.CubeMesh, Assets.MatGroundLight, FString::Printf(TEXT("S2_VillageFence_%02d"), FenceIdx + 1), GFolderSector2);
	}

	// 4. Befahrbare Hinterhof-Garage ("Schrott-Customs light", 16m x 12m x 4,8m, 6m breites Durchfahrtstor!)
	SpawnWalkableBuilding(
		9200.0f,
		5200.0f,
		0.0f,
		1600.0f,
		1200.0f,
		480.0f,
		600.0f,
		420.0f,
		true,
		true,
		true,
		Assets,
		TEXT("S2_BackyardGarage_SchrottCustoms"),
		GFolderSector2
	);

	// 5. Unterirdisches Keller-Versteck (Cutout X in [+5600, +6800], Y in [+5200, +7200], Boden Z = -320 cm)
	constexpr float CellarFloorZ = -320.0f;
	constexpr float CellarSlabT = 40.0f;

	// Unterirdische Bodenplatte (12m x 20m unter dem gesamten Ausschnitt)
	SpawnBoxCentered(
		FVector(6200.0f, 6200.0f, CellarFloorZ - 0.5f * CellarSlabT),
		FVector(1200.0f, 2000.0f, CellarSlabT),
		FRotator::ZeroRotator,
		Assets.CubeMesh,
		Assets.MatRoadDark,
		TEXT("S2_CellarHideout_BasementFloor"),
		GFolderSector2
	);

	// Stuetzwaende rund um den gesamten 12m x 20m Keller-Ausschnitt (Z = -320 .. 0)
	SpawnBoxOnGround(5620.0f, 6200.0f, CellarFloorZ, CellarSlabT, 2000.0f, 320.0f, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S2_CellarHideout_RetainingWest"), GFolderSector2);
	SpawnBoxOnGround(6780.0f, 6200.0f, CellarFloorZ, CellarSlabT, 2000.0f, 320.0f, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S2_CellarHideout_RetainingEast"), GFolderSector2);
	SpawnBoxOnGround(6200.0f, 7180.0f, CellarFloorZ, 1200.0f, CellarSlabT, 320.0f, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S2_CellarHideout_RetainingNorth"), GFolderSector2);
	// Sued-Stuetzwand nur rechts neben der 4m breiten Rampe (X in [6000, 6800])
	SpawnBoxOnGround(6400.0f, 5220.0f, CellarFloorZ, 800.0f, CellarSlabT, 320.0f, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S2_CellarHideout_RetainingSouthEast"), GFolderSector2);

	// Massive Betondecke ueber dem Kellerraum (abdeckt alles ausser dem 4m x 12m Rampen-Abgang X:[5600..6000], Y:[5200..6400])
	SpawnBoxOnGround(6200.0f, 6800.0f, -CellarSlabT, 1200.0f, 800.0f, CellarSlabT, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S2_CellarHideout_BunkerCeilingNorth"), GFolderSector2);
	SpawnBoxOnGround(6400.0f, 5800.0f, -CellarSlabT, 800.0f, 1200.0f, CellarSlabT, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S2_CellarHideout_BunkerCeilingEast"), GFolderSector2);

	// Niedrige Bruestungsmauer am oberirdischen Kellereingang gegen versehentliches Hineinfallen
	SpawnBoxOnGround(6020.0f, 5800.0f, 0.0f, 24.0f, 1200.0f, 100.0f, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S2_CellarHideout_RampParapetInner"), GFolderSector2);
	SpawnBoxOnGround(5580.0f, 5800.0f, 0.0f, 24.0f, 1200.0f, 100.0f, Assets.CubeMesh, Assets.MatStructureGray, TEXT("S2_CellarHideout_RampParapetOuter"), GFolderSector2);

	// Millimetergenaue Betonrampe (4m breit, von Y=5200/Z=0 sanft mit 14,9 Grad hinab auf Y=6400/Z=-320)
	const FVector RampStartTop(5800.0f, 5200.0f, 0.0f);
	const FVector RampEndTop(5800.0f, 6400.0f, CellarFloorZ);
	const FVector RampDelta = RampEndTop - RampStartTop;
	const float RampLength = RampDelta.Size();
	const FVector AxisY = RampDelta / RampLength;
	const FVector AxisX(1.0f, 0.0f, 0.0f);
	const FVector AxisZ = FVector::CrossProduct(AxisX, AxisY).GetSafeNormal();
	const FVector RampCenter = 0.5f * (RampStartTop + RampEndTop) - (0.5f * CellarSlabT) * AxisZ;
	const FRotator RampRot = FRotationMatrix::MakeFromYZ(AxisY, AxisZ).Rotator();

	SpawnBoxCentered(
		RampCenter,
		FVector(380.0f, RampLength, CellarSlabT),
		RampRot,
		Assets.CubeMesh,
		Assets.MatRoadDark,
		TEXT("S2_CellarHideout_AccessRamp"),
		GFolderSector2
	);

	// Loot-Kiste & Feldbett unten im Keller-Versteck (M2-03 Save/Stash-Punkt)
	SpawnBoxOnGround(6450.0f, 6800.0f, CellarFloorZ, 160.0f, 100.0f, 90.0f, Assets.CubeMesh, Assets.MatGroundLight, TEXT("S2_CellarHideout_SafeStashCrate"), GFolderSector2);

	// 6. M1-04 Unebenes Greybox-Terrain (aufgebrochene Asphalt-Bodenwellen & Feldweg-Spurrillen) + Schlamm-Zonen
	auto SpawnRoadUndulation = [&](const float CenterX, const float CenterY, const float WidthY, const float CrestHeightCm, const FString& BaseName)
	{
		// Sanfte beidseitige 9-Grad-Bodenwelle fuer realistischen Chaos-Federungstest ohne haessliche Kanten-Kollision
		SpawnBoxCentered(
			FVector(CenterX - 115.0f, CenterY, 0.5f * CrestHeightCm),
			FVector(240.0f, WidthY, CrestHeightCm),
			FRotator(9.0f, 0.0f, 0.0f),
			Assets.CubeMesh,
			Assets.MatStructureGray,
			BaseName + TEXT("_RampUp"),
			GFolderSector2
		);
		SpawnBoxCentered(
			FVector(CenterX + 115.0f, CenterY, 0.5f * CrestHeightCm),
			FVector(240.0f, WidthY, CrestHeightCm),
			FRotator(-9.0f, 0.0f, 0.0f),
			Assets.CubeMesh,
			Assets.MatStructureGray,
			BaseName + TEXT("_RampDown"),
			GFolderSector2
		);
	};

	// Versetzte Granattrichter-Verwerfungen / aufgebrochene Betonplatten auf der Todesstrasse & dem Schmuggelweg
	SpawnRoadUndulation(-19600.0f, -180.0f, 420.0f, 16.0f, TEXT("S2_UnevenSlab_01_WestLane"));
	SpawnRoadUndulation(-14800.0f,  190.0f, 420.0f, 18.0f, TEXT("S2_UnevenSlab_02_EastLane"));
	SpawnRoadUndulation( -8200.0f,    0.0f, 760.0f, 15.0f, TEXT("S2_UnevenSlab_03_FullWidth"));
	SpawnRoadUndulation( 17600.0f, -160.0f, 440.0f, 18.0f, TEXT("S2_UnevenSlab_04_NorthStretch"));
	SpawnRoadUndulation( -3600.0f, 9450.0f, 420.0f, 20.0f, TEXT("S2_SmugglerRut_01_Left"));
	SpawnRoadUndulation( -2800.0f, 9750.0f, 420.0f, 20.0f, TEXT("S2_SmugglerRut_02_Right"));

	if (UWorld* World = GetWorld())
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		// Schlamm-Zone 1: Offroad-Umfahrung westlich des MP-Checkpoints (X = -44m, Y = -19m, 28m x 12m)
		if (ADDMudZoneActor* CheckpointMud = World->SpawnActor<ADDMudZoneActor>(
			FVector(-4400.0f, -1900.0f, 0.0f),
			FRotator::ZeroRotator,
			SpawnParams))
		{
			CheckpointMud->ConfigureMudZone(FVector(2800.0f, 1200.0f, 6.0f), Assets.MatRoadDark, Assets.PhysMatMud);
			TagAndOrganizeActor(CheckpointMud, TEXT("S2_MudZone_CheckpointBypassWest"), GFolderSector2);
		}

		// Schlamm-Zone 2: Tiefer Rasputiza-Schlamm auf dem Schmuggel-Hinterweg im Dorf (X = +20m, Y = +96m, 36m x 10m)
		if (ADDMudZoneActor* SmugglerMud = World->SpawnActor<ADDMudZoneActor>(
			FVector(2000.0f, 9600.0f, 0.0f),
			FRotator::ZeroRotator,
			SpawnParams))
		{
			SmugglerMud->ConfigureMudZone(FVector(3600.0f, 1000.0f, 7.0f), Assets.MatRoadDark, Assets.PhysMatMud);
			TagAndOrganizeActor(SmugglerMud, TEXT("S2_MudZone_SmugglerDetourEast"), GFolderSector2);
		}

		// Zusaetzliche Buchanka an der Hinterhof-Garage in Sektor 2 fuer schnelle Tests in Dorf/Schlamm
		const float BuchankaRootZ = GetDefault<ADDVehicleBuchanka>()->GetSpawnRootHeightAboveGroundCm();
		if (ADDVehicleBuchanka* GarageBuchanka = World->SpawnActor<ADDVehicleBuchanka>(
			FVector(7800.0f, 5200.0f, 4.0f + BuchankaRootZ),
			FRotator(0.0f, 0.0f, 0.0f),
			SpawnParams))
		{
			TagAndOrganizeActor(GarageBuchanka, TEXT("S2_Buchanka_BackyardGarage"), GFolderSector2);
		}
	}
}

void ADDCorridorGreyboxBuilder::BuildSector3GreyZoneAndRuins(const FLoadedGreyboxAssets& Assets)
{
	// Aufgerissene Zufahrtspur in Sektor 3 & BMP-Fabrikhof (X: +300m .. +432m) - KEINE sauberen Grenzzaeune!
	SpawnBoxOnGround(36600.0f, 0.0f, 0.0f, 13200.0f, 800.0f, 2.0f, Assets.CubeMesh, Assets.MatRoadDark, TEXT("S3_BrokenFactoryApproach_Track"), GFolderSector3);
	SpawnBoxOnGround(40400.0f, 0.0f, 0.0f, 4800.0f, 4000.0f, 2.5f, Assets.CubeMesh, Assets.MatRoadDark, TEXT("S3_BMP_FactoryCourtyard"), GFolderSector3);

	// Schlamm-Zone 3: Zerpfluegte Schlamm-Senke am Eingang zur Grauzone / Sektor 3 (X = +316m, Y = 0m, 24m x 11m)
	if (UWorld* World = GetWorld())
	{
		FActorSpawnParameters MudParams;
		MudParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		if (ADDMudZoneActor* Sector3Mud = World->SpawnActor<ADDMudZoneActor>(
			FVector(31600.0f, 0.0f, 0.0f),
			FRotator::ZeroRotator,
			MudParams))
		{
			Sector3Mud->ConfigureMudZone(FVector(2400.0f, 1100.0f, 7.0f), Assets.MatRoadDark, Assets.PhysMatMud);
			TagAndOrganizeActor(Sector3Mud, TEXT("S3_MudZone_GreyZoneApproach"), GFolderSector3);
		}
	}

	// 1. Drei Industrieruinen im 4x4m-Raster
	// Ruine 1 (Westlich, 24m x 16m, 2-geschossig 8m, mit Zwischendecke auf 4m fuer Drohnenschutz)
	SpawnWalkableBuilding(
		35200.0f,
		-2400.0f,
		0.0f,
		2400.0f,
		1600.0f,
		StandardWallHeightCm,
		400.0f,
		320.0f,
		false,
		true,
		true,
		Assets,
		TEXT("S3_IndustrialRuin_01_WestGround"),
		GFolderSector3
	);
	// Zerschossenes Obergeschoss ohne Dach (offene Silhouette gemaess Concept Art #14)
	SpawnWalkableBuilding(
		35200.0f,
		-2400.0f,
		StandardWallHeightCm + 32.0f,
		2400.0f,
		1600.0f,
		320.0f,
		600.0f,
		280.0f,
		true,
		true,
		false,
		Assets,
		TEXT("S3_IndustrialRuin_01_WestUpperShell"),
		GFolderSector3
	);

	// Ruine 2 (Oestlich, 20m x 16m x 4,8m, befahrbare Werkhallen-Ruine mit Dachrest)
	SpawnWalkableBuilding(
		35600.0f,
		2400.0f,
		0.0f,
		2000.0f,
		1600.0f,
		480.0f,
		520.0f,
		400.0f,
		true,
		true,
		true,
		Assets,
		TEXT("S3_IndustrialRuin_02_EastWorkshop"),
		GFolderSector3
	);

	// Ruine 3 (Noerdliche Montagehalle am BMP-Hof, 16m x 32m x 6m, mit 6,4m breiter Durchbruch-Bresche zum Uebergabe-Korridor!)
	SpawnWalkableBuilding(
		42400.0f,
		0.0f,
		0.0f,
		1600.0f,
		3200.0f,
		600.0f,
		640.0f,
		480.0f,
		true,
		true,
		true,
		Assets,
		TEXT("S3_IndustrialRuin_03_NorthBMPHall"),
		GFolderSector3
	);

	// 2. Verbindliche Stealth-Deckungs-Bloecke mit exakter Brusthoehe (120 cm) fuer geducktes Schleichen!
	// Stehend (180 cm Mannequin) blickt der Spieler darueber zum BMP-Hof; geduckt (~115 cm) komplett verdeckt.
	struct FCoverSpec
	{
		float X;
		float Y;
		float SizeX;
		float SizeY;
		float Yaw;
	};
	const TArray<FCoverSpec> ChestHighCovers = {
		{ 37200.0f,  -900.0f,  80.0f, 400.0f,   0.0f },
		{ 37400.0f, -1100.0f, 400.0f,  80.0f,   0.0f },
		{ 38200.0f,  -600.0f,  80.0f, 400.0f,  12.0f },
		{ 37600.0f,   850.0f,  80.0f, 400.0f, -10.0f },
		{ 38600.0f,  1100.0f, 400.0f,  80.0f,   0.0f },
		{ 39200.0f, -1250.0f,  80.0f, 400.0f,   0.0f },
		{ 39400.0f,  1250.0f,  80.0f, 400.0f,   0.0f },
		{ 40400.0f, -1600.0f, 400.0f,  80.0f,   0.0f }
	};
	for (int32 CoverIdx = 0; CoverIdx < ChestHighCovers.Num(); ++CoverIdx)
	{
		const FCoverSpec& C = ChestHighCovers[CoverIdx];
		SpawnBoxOnGround(
			C.X,
			C.Y,
			0.0f,
			C.SizeX,
			C.SizeY,
			Sector3CrouchCoverHeightCm,
			Assets.CubeMesh,
			Assets.MatGroundLight,
			FString::Printf(TEXT("S3_StealthCover_ChestHigh120cm_%02d"), CoverIdx + 1),
			GFolderSector3,
			FRotator(0.0f, C.Yaw, 0.0f)
		);
	}

	// 3. 1:1-BMP-Blockout im Fabrikhof (Originalmasse BMP-2: 6,76m lang x 2,96m breit x 2,10m hoch + Drohnenkaefig)
	AActor* BmpHull = SpawnBoxOnGround(
		40800.0f,
		200.0f,
		0.0f,
		676.0f,
		296.0f,
		145.0f,
		Assets.CubeMesh,
		Assets.MatGroundLight,
		TEXT("S3_BMP_TargetPlaceholder_Hull"),
		GFolderSector3,
		FRotator(0.0f, -12.0f, 0.0f)
	);
	if (BmpHull != nullptr)
	{
		BmpHull->Tags.AddUnique(FName(TEXT("BMP_HeistTarget")));
	}
	SpawnBoxOnGround(
		40750.0f,
		210.0f,
		145.0f,
		260.0f,
		210.0f,
		65.0f,
		Assets.CubeMesh,
		Assets.MatStructureGray,
		TEXT("S3_BMP_TargetPlaceholder_Turret"),
		GFolderSector3,
		FRotator(0.0f, -12.0f, 0.0f)
	);
	// Angedeuteter aufgeschweisster Drohnenkaefig ("Cope Cage") auf 2,75m Hoehe
	SpawnBoxOnGround(
		40750.0f,
		210.0f,
		270.0f,
		340.0f,
		280.0f,
		12.0f,
		Assets.CubeMesh,
		Assets.MatGroundLight,
		TEXT("S3_BMP_TargetPlaceholder_DroneCage"),
		GFolderSector3,
		FRotator(0.0f, -12.0f, 0.0f)
	);

	// 4. Befahrbarer Uebergabe-Korridor am Nordrand (X: +432m .. +496m, 6,4m Spurbreite, rohe Erdgraben-Boeschungen + Netzbalken)
	// Strikt KEINE sauberen Grenzzaeune oder Wachtuerme (gemaess Art-Rules Zone 5 / Niemandsland)!
	SpawnBoxOnGround(46400.0f, 0.0f, 0.0f, 6400.0f, 640.0f, 2.0f, Assets.CubeMesh, Assets.MatRoadDark, TEXT("S3_HandoverCorridor_DirtTrack"), GFolderSector3);

	// Rohe, unregelmaessige Erdwand-Boeschungen links und rechts des Korridors
	for (int32 Seg = 0; Seg < 8; ++Seg)
	{
		const float SegX = 43600.0f + static_cast<float>(Seg) * 800.0f;
		const float JitterYaw = (Seg % 2 == 0) ? 5.0f : -6.0f;
		SpawnBoxOnGround(SegX, -560.0f, 0.0f, 840.0f, 360.0f, 220.0f, Assets.CubeMesh, Assets.MatStructureGray, FString::Printf(TEXT("S3_HandoverBerm_West_%02d"), Seg + 1), GFolderSector3, FRotator(0.0f, JitterYaw, 0.0f));
		SpawnBoxOnGround(SegX,  560.0f, 0.0f, 840.0f, 360.0f, 220.0f, Assets.CubeMesh, Assets.MatStructureGray, FString::Printf(TEXT("S3_HandoverBerm_East_%02d"), Seg + 1), GFolderSector3, FRotator(0.0f, -JitterYaw, 0.0f));
	}

	// Ueber den Erd-Korridor gespannte Anti-Drohnen-Netze (4,5m Durchfahrtshoehe fuer den BMP-Ausbruch)
	for (int32 NetIdx = 0; NetIdx < 4; ++NetIdx)
	{
		const float NetX = 44000.0f + static_cast<float>(NetIdx) * 1600.0f;
		SpawnBoxOnGround(NetX, 0.0f, 450.0f, 600.0f, 1100.0f, 14.0f, Assets.CubeMesh, Assets.MatGroundLight, FString::Printf(TEXT("S3_HandoverCorridor_CamoNet_%02d"), NetIdx + 1), GFolderSector3);
	}

	// Zerschossene Baumstuempfe im umliegenden Niemandsland (Sektor 3 Atmosphaere)
	UStaticMesh* StumpMesh = (Assets.CylinderMesh != nullptr) ? Assets.CylinderMesh : Assets.CubeMesh;
	const TArray<FVector2D> StumpPositions = {
		{ 32000.0f, -1800.0f }, { 33400.0f,  1900.0f }, { 44800.0f, -1600.0f },
		{ 46200.0f,  1750.0f }, { 47800.0f, -1400.0f }, { 48600.0f,  1500.0f }
	};
	for (int32 StumpIdx = 0; StumpIdx < StumpPositions.Num(); ++StumpIdx)
	{
		SpawnBoxOnGround(
			StumpPositions[StumpIdx].X,
			StumpPositions[StumpIdx].Y,
			0.0f,
			45.0f,
			45.0f,
			260.0f,
			StumpMesh,
			Assets.MatStructureGray,
			FString::Printf(TEXT("S3_ShatteredTreeStump_%02d"), StumpIdx + 1),
			GFolderSector3
		);
	}
}
