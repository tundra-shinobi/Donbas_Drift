// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Core/DDTypes.h"
#include "DDZoneTriggerVolume.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
struct FHitResult;

/**
 * Metrisches Zonen-Trigger-Volumen fuer die Sektoren von "Der Korridor"
 * (Zone_Garrison, Zone_DeathRoad, Zone_GreyZone).
 */
UCLASS()
class DONBAS_DRIFT_API ADDZoneTriggerVolume : public AActor
{
	GENERATED_BODY()

public:
	ADDZoneTriggerVolume();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

#if WITH_EDITOR
	virtual void OnConstruction(const FTransform& Transform) override;
#endif

	/** Konfiguriert Zonen-ID, Ausdehnung (Halbmasse in cm), Prioritaet und Wireframe-Farbe. */
	void ConfigureZone(
		EDDCorridorZone InZoneId,
		const FVector& InBoxExtentCm,
		int32 InPriority,
		const FColor& InWireColor
	);

	/** Prueft geometrisch, ob ein Weltpunkt innerhalb dieses Zonen-Volumens liegt. */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Zones")
	bool ContainsLocation(const FVector& WorldLocation) const;

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Zones")
	EDDCorridorZone GetZoneId() const { return ZoneId; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Zones")
	int32 GetPriority() const { return Priority; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Zones")
	FName GetCanonicalZoneName() const { return DDZones::GetCanonicalZoneName(ZoneId); }

	/** Liefert den lokalisierten Sektornamen aus ST_Locations (Switch-Ready Variante 0 <-> 1). */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Zones")
	FText GetLocalizedZoneName() const;

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Zones")
	UBoxComponent* GetZoneBounds() const { return ZoneBounds; }

	FColor GetZoneWireColor() const { return ZoneWireColor; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Zones")
	TObjectPtr<UBoxComponent> ZoneBounds;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Zones")
	EDDCorridorZone ZoneId = EDDCorridorZone::None;

	/** Hoehere Prioritaet gewinnt bei ueberlappenden Grenzbereichen. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Zones")
	int32 Priority = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Zones")
	FColor ZoneWireColor = FColor(75, 84, 59, 255);

private:
	UFUNCTION()
	void HandleBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	UFUNCTION()
	void HandleEndOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);
};
