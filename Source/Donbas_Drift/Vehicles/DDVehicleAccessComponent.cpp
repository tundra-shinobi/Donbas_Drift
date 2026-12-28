// Copyright Donbass Drift Team. All Rights Reserved.

#include "Vehicles/DDVehicleAccessComponent.h"
#include "Character/DDCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Donbas_Drift.h"
#include "Engine/World.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"

UDDVehicleAccessComponent::UDDVehicleAccessComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	InitializeDefaultBuchankaDoors();
}

void UDDVehicleAccessComponent::InitializeDefaultBuchankaDoors()
{
	DoorSlots.Reset();

	// 1:1 UAZ-452 "Buchanka" (4,52m lang x 1,94m breit):
	// 1) Fahrertuer vorne links, 2) Beifahrertuer vorne rechts, 3) Seitentuer rechts Mitte, 4) Hecktuer hinten
	FDDVehicleDoorSlot DriverFL;
	DriverFL.DoorId = FName(TEXT("Driver_FrontLeft"));
	DriverFL.SeatIndex = 0;
	DriverFL.LocalEntryOffsetCm = FVector(125.0f, -155.0f, 0.0f);
	DriverFL.LocalSeatOffsetCm = FVector(125.0f, -48.0f, 55.0f);
	DoorSlots.Add(DriverFL);

	FDDVehicleDoorSlot PassengerFR;
	PassengerFR.DoorId = FName(TEXT("Passenger_FrontRight"));
	PassengerFR.SeatIndex = 1;
	PassengerFR.LocalEntryOffsetCm = FVector(125.0f, 155.0f, 0.0f);
	PassengerFR.LocalSeatOffsetCm = FVector(125.0f, 48.0f, 55.0f);
	DoorSlots.Add(PassengerFR);

	FDDVehicleDoorSlot CargoSideR;
	CargoSideR.DoorId = FName(TEXT("Cargo_SideRight"));
	CargoSideR.SeatIndex = 2;
	CargoSideR.LocalEntryOffsetCm = FVector(-20.0f, 155.0f, 0.0f);
	CargoSideR.LocalSeatOffsetCm = FVector(-20.0f, 45.0f, 55.0f);
	DoorSlots.Add(CargoSideR);

	FDDVehicleDoorSlot CargoRear;
	CargoRear.DoorId = FName(TEXT("Cargo_RearBack"));
	CargoRear.SeatIndex = 3;
	CargoRear.LocalEntryOffsetCm = FVector(-285.0f, 0.0f, 0.0f);
	CargoRear.LocalSeatOffsetCm = FVector(-155.0f, 0.0f, -25.0f);
	DoorSlots.Add(CargoRear);
}

void UDDVehicleAccessComponent::InitializeDefaultKamAZDoors()
{
	DoorSlots.Reset();

	// 1:1 KamAZ-6x6 (7,96m lang x 2,50m breit): 2 hohe Kabinentueren vorne links & rechts
	FDDVehicleDoorSlot DriverFL;
	DriverFL.DoorId = FName(TEXT("KamAZ_DriverLeft"));
	DriverFL.SeatIndex = 0;
	DriverFL.LocalEntryOffsetCm = FVector(245.0f, -185.0f, 0.0f);
	DriverFL.LocalSeatOffsetCm = FVector(250.0f, -68.0f, 20.0f);
	DoorSlots.Add(DriverFL);

	FDDVehicleDoorSlot PassengerFR;
	PassengerFR.DoorId = FName(TEXT("KamAZ_PassengerRight"));
	PassengerFR.SeatIndex = 1;
	PassengerFR.LocalEntryOffsetCm = FVector(245.0f, 185.0f, 0.0f);
	PassengerFR.LocalSeatOffsetCm = FVector(250.0f, 68.0f, 20.0f);
	DoorSlots.Add(PassengerFR);

	MaxDoorInteractionDistanceCm = 360.0f;
}

void UDDVehicleAccessComponent::ConfigureDoorSlots(const TArray<FDDVehicleDoorSlot>& InDoorSlots)
{
	DoorSlots = InDoorSlots;
}

bool UDDVehicleAccessComponent::HasAvailableDoor() const
{
	for (const FDDVehicleDoorSlot& Slot : DoorSlots)
	{
		if (!Slot.Occupant.IsValid())
		{
			return true;
		}
	}
	return false;
}

int32 UDDVehicleAccessComponent::FindClosestAvailableDoorIndex(const FVector& WorldLocation) const
{
	const AActor* VehicleActor = GetOwner();
	if (VehicleActor == nullptr)
	{
		return INDEX_NONE;
	}

	const FTransform VehicleTransform = VehicleActor->GetActorTransform();
	const float MaxDistSq = FMath::Square(MaxDoorInteractionDistanceCm);

	int32 BestIndex = INDEX_NONE;
	float BestDistSq = MaxDistSq;

	for (int32 Idx = 0; Idx < DoorSlots.Num(); ++Idx)
	{
		const FDDVehicleDoorSlot& Slot = DoorSlots[Idx];
		if (Slot.Occupant.IsValid())
		{
			continue;
		}

		const FVector DoorWorldPos = VehicleTransform.TransformPosition(Slot.LocalEntryOffsetCm);
		const float DistSq = FVector::DistSquared2D(WorldLocation, DoorWorldPos);
		if (DistSq <= BestDistSq)
		{
			BestDistSq = DistSq;
			BestIndex = Idx;
		}
	}

	return BestIndex;
}

bool UDDVehicleAccessComponent::TryEnterVehicle(ADDCharacter* EnteringCharacter)
{
	APawn* VehiclePawn = Cast<APawn>(GetOwner());
	if (EnteringCharacter == nullptr || VehiclePawn == nullptr)
	{
		return false;
	}

	const int32 DoorIdx = FindClosestAvailableDoorIndex(EnteringCharacter->GetActorLocation());
	if (DoorIdx == INDEX_NONE)
	{
		return false;
	}

	AController* CharController = EnteringCharacter->GetController();
	FDDVehicleDoorSlot& ChosenSlot = DoorSlots[DoorIdx];
	ChosenSlot.Occupant = EnteringCharacter;
	ActiveControllingOccupant = EnteringCharacter;

	EnteringCharacter->NotifyEnteredVehicle(
		VehiclePawn,
		this,
		ChosenSlot.DoorId,
		ChosenSlot.LocalSeatOffsetCm,
		ChosenSlot.LocalSeatRotation
	);

	if (CharController != nullptr)
	{
		CharController->Possess(VehiclePawn);
	}

	UE_LOG(
		LogDonbassDrift,
		Verbose,
		TEXT("Entered '%s' via door '%s' (Seat %d)"),
		*VehiclePawn->GetName(),
		*ChosenSlot.DoorId.ToString(),
		ChosenSlot.SeatIndex
	);

	return true;
}

bool UDDVehicleAccessComponent::TryExitOccupant(ADDCharacter* ExitingCharacter)
{
	APawn* VehiclePawn = Cast<APawn>(GetOwner());
	if (ExitingCharacter == nullptr || VehiclePawn == nullptr)
	{
		return false;
	}

	int32 OccupiedDoorIdx = INDEX_NONE;
	for (int32 Idx = 0; Idx < DoorSlots.Num(); ++Idx)
	{
		if (DoorSlots[Idx].Occupant.Get() == ExitingCharacter)
		{
			OccupiedDoorIdx = Idx;
			break;
		}
	}

	if (OccupiedDoorIdx == INDEX_NONE)
	{
		return false;
	}

	FTransform SafeExitTransform;
	FName UsedDoorId = NAME_None;
	if (!FindSafeExitTransform(ExitingCharacter, OccupiedDoorIdx, SafeExitTransform, UsedDoorId))
	{
		return false;
	}

	AController* VehicleController = VehiclePawn->GetController();
	DoorSlots[OccupiedDoorIdx].Occupant.Reset();
	if (ActiveControllingOccupant.Get() == ExitingCharacter)
	{
		ActiveControllingOccupant.Reset();
	}

	ExitingCharacter->NotifyExitedVehicle(SafeExitTransform);

	if (VehicleController != nullptr)
	{
		VehicleController->Possess(ExitingCharacter);
	}

	UE_LOG(
		LogDonbassDrift,
		Verbose,
		TEXT("Exited '%s' via door '%s'"),
		*VehiclePawn->GetName(),
		*UsedDoorId.ToString()
	);

	return true;
}

bool UDDVehicleAccessComponent::TryExitForController(AController* ActiveVehicleController)
{
	if (ActiveControllingOccupant.IsValid())
	{
		return TryExitOccupant(ActiveControllingOccupant.Get());
	}

	for (const FDDVehicleDoorSlot& Slot : DoorSlots)
	{
		if (Slot.Occupant.IsValid())
		{
			return TryExitOccupant(Slot.Occupant.Get());
		}
	}

	(void)ActiveVehicleController;
	return false;
}

bool UDDVehicleAccessComponent::FindSafeExitTransform(
	const ADDCharacter* ExitingCharacter,
	const int32 PreferredDoorIndex,
	FTransform& OutWorldTransform,
	FName& OutUsedDoorId) const
{
	const AActor* VehicleActor = GetOwner();
	UWorld* World = GetWorld();
	if (VehicleActor == nullptr || World == nullptr || ExitingCharacter == nullptr || DoorSlots.IsEmpty())
	{
		return false;
	}

	float CapsuleRadius = 38.0f;
	float StandingHalfHeight = 90.0f;
	if (const UCapsuleComponent* Capsule = ExitingCharacter->GetCapsuleComponent())
	{
		CapsuleRadius = Capsule->GetScaledCapsuleRadius();
		StandingHalfHeight = ExitingCharacter->GetStandingCapsuleHalfHeightCm();
	}

	// Zuerst die Einstiegstuer pruefen, danach alle anderen Tueren als Ausweichpunkte
	TArray<int32> CandidateIndices;
	if (DoorSlots.IsValidIndex(PreferredDoorIndex))
	{
		CandidateIndices.Add(PreferredDoorIndex);
	}
	for (int32 Idx = 0; Idx < DoorSlots.Num(); ++Idx)
	{
		if (Idx != PreferredDoorIndex)
		{
			CandidateIndices.Add(Idx);
		}
	}

	const FTransform VehicleTransform = VehicleActor->GetActorTransform();
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(DDVehicleExitSweep), false);
	QueryParams.AddIgnoredActor(VehicleActor);
	QueryParams.AddIgnoredActor(ExitingCharacter);

	const FCollisionShape TestCapsule = FCollisionShape::MakeCapsule(CapsuleRadius, StandingHalfHeight);

	for (const int32 CandidateIdx : CandidateIndices)
	{
		const FDDVehicleDoorSlot& Slot = DoorSlots[CandidateIdx];
		const FVector RawExitXY = VehicleTransform.TransformPosition(Slot.LocalEntryOffsetCm);

		// Bodenhöhe unterhalb der Tür ermitteln (ausreichend tief fuer hochbeinige 6x6-LKW auf Gefaelle)
		FHitResult GroundHit;
		const FVector TraceStart = RawExitXY + FVector(0.0f, 0.0f, 160.0f);
		const FVector TraceEnd = RawExitXY - FVector(0.0f, 0.0f, 360.0f);
		float GroundZ = VehicleActor->GetActorLocation().Z;
		if (World->LineTraceSingleByChannel(GroundHit, TraceStart, TraceEnd, ECC_Visibility, QueryParams))
		{
			GroundZ = GroundHit.ImpactPoint.Z;
		}

		const FVector CandidateCapsuleCenter(RawExitXY.X, RawExitXY.Y, GroundZ + StandingHalfHeight + 3.0f);

		// Sichtlinie vom Fahrzeugmittelpunkt zur Tür prüfen (verhindert Ausstieg DURCH dünne Wände!)
		FHitResult WallCheckHit;
		const FVector HullCenter = VehicleActor->GetActorLocation() + FVector(0.0f, 0.0f, StandingHalfHeight);
		const bool bWallBetweenHullAndDoor = World->LineTraceSingleByChannel(
			WallCheckHit,
			HullCenter,
			CandidateCapsuleCenter,
			ECC_WorldStatic,
			QueryParams
		);
		if (bWallBetweenHullAndDoor)
		{
			continue;
		}

		const bool bBlocked = World->OverlapBlockingTestByChannel(
			CandidateCapsuleCenter,
			FQuat::Identity,
			ECC_Pawn,
			TestCapsule,
			QueryParams
		);

		if (!bBlocked)
		{
			const FVector OutwardDir = (CandidateCapsuleCenter - HullCenter).GetSafeNormal2D();
			const FRotator ExitRotation = OutwardDir.IsNearlyZero()
				? VehicleActor->GetActorRotation()
				: OutwardDir.Rotation();

			OutWorldTransform = FTransform(ExitRotation, CandidateCapsuleCenter, FVector::OneVector);
			OutUsedDoorId = Slot.DoorId;
			return true;
		}
	}

	// Notfall-Fallback auf dem Fahrzeugdach, falls alle 4 Seiten eingemauert sind
	OutWorldTransform = FTransform(
		VehicleActor->GetActorRotation(),
		VehicleActor->GetActorLocation() + FVector(0.0f, 0.0f, 230.0f + StandingHalfHeight),
		FVector::OneVector
	);
	OutUsedDoorId = FName(TEXT("RoofEmergencyExit"));
	return true;
}
