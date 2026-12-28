// Copyright Donbass Drift Team. All Rights Reserved.

#include "Vehicles/DDVehicleTrunkComponent.h"

UDDVehicleTrunkComponent::UDDVehicleTrunkComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UDDVehicleTrunkComponent::ConfigureCapacity(const int32 InMaxSlots, const float InMaxWeightKg)
{
	MaxSlots = FMath::Max(1, InMaxSlots);
	MaxWeightKg = FMath::Max(1.0f, InMaxWeightKg);
}

bool UDDVehicleTrunkComponent::TryAddItem(const FName ItemId, const int32 Quantity, const float UnitWeightKg)
{
	if (ItemId.IsNone() || Quantity <= 0 || UnitWeightKg < 0.0f)
	{
		return false;
	}

	const float AddedWeightKg = static_cast<float>(Quantity) * UnitWeightKg;
	if (GetCurrentWeightKg() + AddedWeightKg > MaxWeightKg + KINDA_SMALL_NUMBER)
	{
		return false;
	}

	for (FDDTrunkItemEntry& Existing : Items)
	{
		if (Existing.ItemId == ItemId)
		{
			Existing.Quantity += Quantity;
			Existing.UnitWeightKg = UnitWeightKg;
			OnTrunkChanged.Broadcast();
			return true;
		}
	}

	if (Items.Num() >= MaxSlots)
	{
		return false;
	}

	FDDTrunkItemEntry NewEntry;
	NewEntry.ItemId = ItemId;
	NewEntry.Quantity = Quantity;
	NewEntry.UnitWeightKg = UnitWeightKg;
	Items.Add(NewEntry);

	OnTrunkChanged.Broadcast();
	return true;
}

bool UDDVehicleTrunkComponent::TryRemoveItem(const FName ItemId, const int32 QuantityToRemove)
{
	if (ItemId.IsNone() || QuantityToRemove <= 0)
	{
		return false;
	}

	for (int32 Idx = 0; Idx < Items.Num(); ++Idx)
	{
		if (Items[Idx].ItemId == ItemId)
		{
			if (Items[Idx].Quantity < QuantityToRemove)
			{
				return false;
			}

			Items[Idx].Quantity -= QuantityToRemove;
			if (Items[Idx].Quantity <= 0)
			{
				Items.RemoveAt(Idx);
			}

			OnTrunkChanged.Broadcast();
			return true;
		}
	}

	return false;
}

void UDDVehicleTrunkComponent::ClearTrunk()
{
	if (!Items.IsEmpty())
	{
		Items.Empty();
		OnTrunkChanged.Broadcast();
	}
}

int32 UDDVehicleTrunkComponent::GetItemQuantity(const FName ItemId) const
{
	for (const FDDTrunkItemEntry& Entry : Items)
	{
		if (Entry.ItemId == ItemId)
		{
			return Entry.Quantity;
		}
	}
	return 0;
}

float UDDVehicleTrunkComponent::GetCurrentWeightKg() const
{
	float TotalKg = 0.0f;
	for (const FDDTrunkItemEntry& Entry : Items)
	{
		TotalKg += Entry.GetStackWeightKg();
	}
	return TotalKg;
}

float UDDVehicleTrunkComponent::GetRemainingWeightCapacityKg() const
{
	return FMath::Max(0.0f, MaxWeightKg - GetCurrentWeightKg());
}
