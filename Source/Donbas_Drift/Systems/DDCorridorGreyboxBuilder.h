// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DDCorridorGreyboxBuilder.generated.h"

class UMaterialInterface;
class UPhysicalMaterial;
class UStaticMesh;

/**
 * Editor-Builder-Actor fuer das 1x1-km Blockout-Level "Der Korridor" (M1-02)
 * im realen 1:1-Massstab (1 UU = 1 cm) und modularen 4x4m-Raster (400 cm).
 */
UCLASS()
class DONBAS_DRIFT_API ADDCorridorGreyboxBuilder : public AActor
{
	GENERATED_BODY()

public:
	ADDCorridorGreyboxBuilder();

	/** Erzeugt (oder erneuert) das komplette 1x1-km Blockout-Layout inkl. Zonen-Trigger-Volumes. */
	UFUNCTION(CallInEditor, Category = "Donbass Drift|Greybox Builder")
	void RebuildCorridorBlockout();

	/** Entfernt alle vom Builder erzeugten Blockout- und Zonen-Actors aus dem aktuellen Level. */
	UFUNCTION(CallInEditor, Category = "Donbass Drift|Greybox Builder")
	void ClearCorridorBlockout();

	/** Modulares Basisraster in Zentimetern (4,0 m = 400 cm). */
	UPROPERTY(EditAnywhere, Category = "Donbass Drift|Greybox Specs")
	float GridModuleSizeCm = 400.0f;

	/** Verbindliche Brusthoehe der Stealth-Deckungen in Sektor 3 (1,20 m = 120 cm fuer UE5-Mannequin). */
	UPROPERTY(EditAnywhere, Category = "Donbass Drift|Greybox Specs")
	float Sector3CrouchCoverHeightCm = 120.0f;

	/** Standard-Raumhoehe modularer 1-geschossiger Gebaeude (4,0 m = 400 cm). */
	UPROPERTY(EditAnywhere, Category = "Donbass Drift|Greybox Specs")
	float StandardWallHeightCm = 400.0f;

private:
	struct FLoadedGreyboxAssets
	{
		UStaticMesh* CubeMesh = nullptr;
		UStaticMesh* CylinderMesh = nullptr;
		UMaterialInterface* MatGroundLight = nullptr;
		UMaterialInterface* MatStructureGray = nullptr;
		UMaterialInterface* MatRoadDark = nullptr;
		UPhysicalMaterial* PhysMatAsphalt = nullptr;
		UPhysicalMaterial* PhysMatMud = nullptr;
	};

	bool LoadGreyboxAssets(FLoadedGreyboxAssets& OutAssets) const;

	void BuildTerrainAndCellarCutout(const FLoadedGreyboxAssets& Assets);
	void BuildAtmosphereAndLighting();
	void BuildZoneVolumesAndSpawns();
	void BuildSector1Garrison(const FLoadedGreyboxAssets& Assets);
	void BuildSector2DeathRoadAndVillage(const FLoadedGreyboxAssets& Assets);
	void BuildSector3GreyZoneAndRuins(const FLoadedGreyboxAssets& Assets);

	AActor* SpawnBoxCentered(
		const FVector& CenterCm,
		const FVector& SizeCm,
		const FRotator& Rotation,
		UStaticMesh* Mesh,
		UMaterialInterface* Material,
		const FString& Label,
		const FName& InFolderPath
	);

	AActor* SpawnBoxOnGround(
		float CenterXCm,
		float CenterYCm,
		float BaseZCm,
		float SizeXCm,
		float SizeYCm,
		float HeightZCm,
		UStaticMesh* Mesh,
		UMaterialInterface* Material,
		const FString& Label,
		const FName& InFolderPath,
		const FRotator& Rotation = FRotator::ZeroRotator
	);

	/**
	 * Erzeugt ein echt begehbares 4x4m-Raster-Gebaeude mit Dachplatte (fuer M1-05 Drohnen-Sichtschutz)
	 * und einer zentrierten Tueroeffnung auf der Sued- (-Y) oder Westseite (-X), optional mit Durchfahrt.
	 */
	void SpawnWalkableBuilding(
		float CenterXCm,
		float CenterYCm,
		float BaseZCm,
		float SizeXCm,
		float SizeYCm,
		float WallHeightCm,
		float DoorWidthCm,
		float DoorHeightCm,
		bool bDoorOnXFace,
		bool bThroughOpeningBothSides,
		bool bIncludeRoof,
		const FLoadedGreyboxAssets& Assets,
		const FString& BaseLabel,
		const FName& InFolderPath
	);
};
