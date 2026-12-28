// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DDVehicleAccessComponent.generated.h"

class AController;
class ADDCharacter;

/**
 * Beschreibt eine einzelne Fahrzeugtuer samt zugehoerigem Sitzplatz im lokalen Fahrzeug-Koordinatensystem.
 */
USTRUCT(BlueprintType)
struct DONBAS_DRIFT_API FDDVehicleDoorSlot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Door")
	FName DoorId = NAME_None;

	/** 0 = Fahrersitz, >= 1 = Beifahrer-/Laderaumsitze. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Door")
	int32 SeatIndex = 0;

	/** Lokale Aussenposition vor der Tuer (in cm) fuer Distanzpruefung und sicheren Ausstieg. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Door")
	FVector LocalEntryOffsetCm = FVector(0.0f, -135.0f, 0.0f);

	/** Lokale Sitzposition im Fahrzeuginnenraum (in cm). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Door")
	FVector LocalSeatOffsetCm = FVector(0.0f, -45.0f, 35.0f);

	/** Lokale Blickrichtung auf dem Sitz. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Door")
	FRotator LocalSeatRotation = FRotator::ZeroRotator;

	/** Aktueller Insasse dieses Tuer-/Sitz-Slots (Transient). */
	TWeakObjectPtr<ADDCharacter> Occupant;
};

/**
 * Wiederverwendbare Tuer- und Sitzplatz-Komponente fuer Fahrzeuge (M1-03 & Chaos Vehicles in M1-04).
 * Waehlt beim Einsteigen die naechstgelegene freie Tuer und prueft beim Aussteigen per Capsule-Sweep auf Hindernisse.
 */
UCLASS(ClassGroup = (DonbassDrift), meta = (BlueprintSpawnableComponent))
class DONBAS_DRIFT_API UDDVehicleAccessComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDDVehicleAccessComponent();

	/** Konfiguriert das Standard-4-Tuer-Layout einer UAZ-452 "Buchanka" (1:1-Massstab). */
	void InitializeDefaultBuchankaDoors();

	/** Konfiguriert das Standard-2-Tuer-Layout einer KamAZ-6x6 / Ural-4320 Frontlenker-Kabine (1:1-Massstab). */
	void InitializeDefaultKamAZDoors();

	/** Setzt ein beliebiges Tuer-/Sitz-Layout (z. B. aus Fahrzeug-Subklassen oder Blueprints). */
	void ConfigureDoorSlots(const TArray<FDDVehicleDoorSlot>& InDoorSlots);

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle Access")
	bool HasAvailableDoor() const;

	/** Ermittelt den Index der naechstgelegenen freien Tuer zur gegebenen Weltkoordinate (oder INDEX_NONE). */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle Access")
	int32 FindClosestAvailableDoorIndex(const FVector& WorldLocation) const;

	/** Laesst den Charakter ueber die naechstgelegene freie Tuer einsteigen. */
	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Vehicle Access")
	bool TryEnterVehicle(ADDCharacter* EnteringCharacter);

	/** Laesst einen bestimmten Insassen an seiner Einstiegstuer (oder einer freien Ausweichtuer) aussteigen. */
	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Vehicle Access")
	bool TryExitOccupant(ADDCharacter* ExitingCharacter);

	/** Laesst den vom gegebenen Controller gesteuerten Insassen aussteigen (Aufruf bei [E] im Fahrzeug). */
	bool TryExitForController(AController* ActiveVehicleController);

	const TArray<FDDVehicleDoorSlot>& GetDoorSlots() const { return DoorSlots; }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Vehicle Access")
	TArray<FDDVehicleDoorSlot> DoorSlots;

	/** Maximaler Abstand (in cm) zur naechsten Tuer fuer den Einstieg. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Vehicle Access")
	float MaxDoorInteractionDistanceCm = 320.0f;

private:
	bool FindSafeExitTransform(
		const ADDCharacter* ExitingCharacter,
		int32 PreferredDoorIndex,
		FTransform& OutWorldTransform,
		FName& OutUsedDoorId
	) const;

	TWeakObjectPtr<ADDCharacter> ActiveControllingOccupant;
};
