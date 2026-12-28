// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Vehicles/DDVehicleTypes.h"
#include "DDVehicleTrunkComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDDOnVehicleTrunkChangedSignature);

/**
 * Datengetriebene Kofferraum-/Laderaum-Inventar-Komponente fuer Fahrzeuge (M1-04, Basis fuer M2-03 & M2-05).
 * Begrenzt gelagerte Gegenstaende sowohl nach Slot-Anzahl als auch nach Gesamtgewicht (kg) aus DT_VehicleConfig.
 */
UCLASS(ClassGroup = (DonbassDrift), meta = (BlueprintSpawnableComponent))
class DONBAS_DRIFT_API UDDVehicleTrunkComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDDVehicleTrunkComponent();

	/** Konfiguriert Kapazitaetsgrenzen aus DT_VehicleConfig. */
	void ConfigureCapacity(int32 InMaxSlots, float InMaxWeightKg);

	/** Fuegt einen Item-Stack hinzu, sofern Slots und Gewichtslimit ausreichen. */
	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Vehicle Trunk")
	bool TryAddItem(FName ItemId, int32 Quantity, float UnitWeightKg);

	/** Entfernt eine Teil- oder Gesamtmenge eines Items aus dem Kofferraum. */
	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Vehicle Trunk")
	bool TryRemoveItem(FName ItemId, int32 QuantityToRemove);

	/** Leert den gesamten Kofferraum. */
	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Vehicle Trunk")
	void ClearTrunk();

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle Trunk")
	int32 GetItemQuantity(FName ItemId) const;

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle Trunk")
	int32 GetUsedSlots() const { return Items.Num(); }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle Trunk")
	int32 GetMaxSlots() const { return MaxSlots; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle Trunk")
	float GetCurrentWeightKg() const;

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle Trunk")
	float GetMaxWeightKg() const { return MaxWeightKg; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle Trunk")
	float GetRemainingWeightCapacityKg() const;

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle Trunk")
	const TArray<FDDTrunkItemEntry>& GetItems() const { return Items; }

	UPROPERTY(BlueprintAssignable, Category = "Donbass Drift|Vehicle Trunk")
	FDDOnVehicleTrunkChangedSignature OnTrunkChanged;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Vehicle Trunk", meta = (ClampMin = "1"))
	int32 MaxSlots = 8;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Vehicle Trunk", meta = (ClampMin = "1.0"))
	float MaxWeightKg = 250.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Vehicle Trunk")
	TArray<FDDTrunkItemEntry> Items;
};
