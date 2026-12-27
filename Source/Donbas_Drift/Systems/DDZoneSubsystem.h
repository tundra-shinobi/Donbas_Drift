// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Core/DDTypes.h"
#include "DDZoneSubsystem.generated.h"

class ADDZoneTriggerVolume;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(
	FOnDDActorZoneChanged,
	AActor*,
	Actor,
	EDDCorridorZone,
	PreviousZone,
	EDDCorridorZone,
	NewZone
);

/**
 * Welt-Subsystem zur C++20- und Blueprint-Abfrage der drei Korridor-Sektoren
 * (Zone_Garrison, Zone_DeathRoad, Zone_GreyZone).
 */
UCLASS()
class DONBAS_DRIFT_API UDDZoneSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Deinitialize() override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	virtual bool IsTickable() const override;

	void RegisterZoneVolume(ADDZoneTriggerVolume* Volume);
	void UnregisterZoneVolume(ADDZoneTriggerVolume* Volume);
	void NotifyActorZoneOverlapChanged(AActor* Actor);

	/** Ermittelt den aktiven Sektor fuer eine beliebige Weltkoordinate. */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Zones")
	EDDCorridorZone GetZoneAtLocation(const FVector& WorldLocation) const;

	/** Ermittelt den aktiven Sektor eines Actors (z. B. Spieler oder Fahrzeug). */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Zones")
	EDDCorridorZone GetActorZone(const AActor* Actor) const;

	/** Liefert das platzierte Trigger-Volume einer bestimmten Zone (oder nullptr). */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Zones")
	ADDZoneTriggerVolume* FindZoneVolume(EDDCorridorZone Zone) const;

	/** Liefert den lokalisierten Anzeigenamen aus ST_Locations (Switch-Ready Variante 0 <-> 1). */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Zones")
	FText GetZoneDisplayName(EDDCorridorZone Zone) const;

	/** Schaltet die 3D-Debug-Visualisierung aller Zonen-Volumes ein oder aus. */
	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Zones")
	void SetDebugDrawZones(bool bEnabled) { bDebugDrawZones = bEnabled; }

	/** Feuert, sobald ein Pawn oder Fahrzeug in einen anderen Sektor wechselt. */
	UPROPERTY(BlueprintAssignable, Category = "Donbass Drift|Zones")
	FOnDDActorZoneChanged OnActorZoneChanged;

private:
	void GatherVolumesForQuery(TArray<const ADDZoneTriggerVolume*>& OutVolumes) const;

	UPROPERTY(Transient)
	TArray<TObjectPtr<ADDZoneTriggerVolume>> RegisteredVolumes;

	TMap<TWeakObjectPtr<AActor>, EDDCorridorZone> CachedActorZones;

	bool bDebugDrawZones = false;
};
