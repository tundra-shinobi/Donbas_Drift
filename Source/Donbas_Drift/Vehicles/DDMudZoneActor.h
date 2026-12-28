// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DDMudZoneActor.generated.h"

class UBoxComponent;
class UMaterialInterface;
class UPhysicalMaterial;
class UStaticMeshComponent;

/**
 * Platzierbare Schlamm-Zone ("Rasputiza") fuer Greybox- & Produktions-Maps (M1-04).
 * Kombiniert eine befahrbare Oberflaechenplatte samt PM_DDMud-PhysicalMaterial (reduzierte Reifenhaftung)
 * mit einem Trigger-Volumen fuer geschwindigkeitsabhaengigen viskosen Rollwiderstand.
 */
UCLASS()
class DONBAS_DRIFT_API ADDMudZoneActor : public AActor
{
	GENERATED_BODY()

public:
	ADDMudZoneActor();

	/** Konfiguriert Ausdehnung (in cm), Material und PhysicalMaterial beim Level-Build. */
	void ConfigureMudZone(
		const FVector& ZoneSizeCm,
		UMaterialInterface* VisualMaterial = nullptr,
		UPhysicalMaterial* MudPhysMat = nullptr
	);

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Mud Zone")
	float GetViscousDragCoefficient() const { return ViscousDragCoefficient; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Mud Zone")
	float GetMudDepthFactor() const { return MudDepthFactor; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MudBedMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> MudOverlapBox;

	/** Basis-Koeffizient fuer viskosen Rollwiderstand im Schlamm (N pro cm/s Fahrzeuggeschwindigkeit). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Mud Zone", meta = (ClampMin = "0.0"))
	float ViscousDragCoefficient = 240.0f;

	/** Normierte Schlammtiefe (0.5 = flacher Matsch, 1.0 = tiefer Rasputiza-Schlamm). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Mud Zone", meta = (ClampMin = "0.1", ClampMax = "2.5"))
	float MudDepthFactor = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Mud Zone")
	TObjectPtr<UPhysicalMaterial> MudPhysicalMaterial;
};
