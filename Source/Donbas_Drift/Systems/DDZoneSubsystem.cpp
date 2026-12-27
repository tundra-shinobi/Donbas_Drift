// Copyright Donbass Drift Team. All Rights Reserved.

#include "Systems/DDZoneSubsystem.h"
#include "Components/BoxComponent.h"
#include "Donbas_Drift.h"
#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "Internationalization/Text.h"
#include "Systems/DDZoneTriggerVolume.h"

namespace
{
	FAutoConsoleCommand GQueryPlayerZoneCmd(
		TEXT("dd.QueryPlayerZone"),
		TEXT("Gibt den aktuellen Korridor-Sektor (Zone_Garrison / Zone_DeathRoad / Zone_GreyZone) des Spielers aus."),
		FConsoleCommandWithWorldDelegate::CreateLambda([](UWorld* World)
		{
			if (World == nullptr)
			{
				return;
			}

			const UDDZoneSubsystem* ZoneSubsystem = World->GetSubsystem<UDDZoneSubsystem>();
			if (ZoneSubsystem == nullptr)
			{
				return;
			}

			FVector QueryLocation = FVector::ZeroVector;
			FString SubjectLabel = TEXT("WorldOrigin");

			if (const APlayerController* PC = World->GetFirstPlayerController())
			{
				if (const APawn* Pawn = PC->GetPawn())
				{
					QueryLocation = Pawn->GetActorLocation();
					SubjectLabel = Pawn->GetName();
				}
				else if (PC->PlayerCameraManager != nullptr)
				{
					QueryLocation = PC->PlayerCameraManager->GetCameraLocation();
					SubjectLabel = TEXT("SpectatorCamera");
				}
			}

			const EDDCorridorZone CurrentZone = ZoneSubsystem->GetZoneAtLocation(QueryLocation);
			const FName CanonicalName = DDZones::GetCanonicalZoneName(CurrentZone);
			const FString LocalizedName = ZoneSubsystem->GetZoneDisplayName(CurrentZone).ToString();

			const FString Msg = FString::Printf(
				TEXT("[%s] Pos=(%.0f, %.0f, %.0f) -> Zone=%s (\"%s\")"),
				*SubjectLabel,
				QueryLocation.X,
				QueryLocation.Y,
				QueryLocation.Z,
				*CanonicalName.ToString(),
				*LocalizedName
			);

			UE_LOG(LogDonbassDrift, Display, TEXT("%s"), *Msg);
			if (GEngine != nullptr)
			{
				GEngine->AddOnScreenDebugMessage(-1, 8.0f, FColor(234, 214, 181), Msg);
			}
		})
	);

	FAutoConsoleCommand GDebugZonesCmd(
		TEXT("dd.DebugZones"),
		TEXT("Schaltet die 3D-Visualisierung der Korridor-Zonen ein oder aus: dd.DebugZones <0|1>."),
		FConsoleCommandWithWorldArgsAndOutputDeviceDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World, FOutputDevice& /*Ar*/)
		{
			if (World == nullptr)
			{
				return;
			}

			if (UDDZoneSubsystem* ZoneSubsystem = World->GetSubsystem<UDDZoneSubsystem>())
			{
				const bool bEnable = (Args.Num() == 0) ? true : (FCString::Atoi(*Args[0]) != 0);
				ZoneSubsystem->SetDebugDrawZones(bEnable);
				UE_LOG(LogDonbassDrift, Display, TEXT("dd.DebugZones = %s"), bEnable ? TEXT("ON") : TEXT("OFF"));
			}
		})
	);
}

void UDDZoneSubsystem::Deinitialize()
{
	RegisteredVolumes.Empty();
	CachedActorZones.Empty();
	Super::Deinitialize();
}

void UDDZoneSubsystem::Tick(const float /*DeltaTime*/)
{
	UWorld* World = GetWorld();
	if (World == nullptr || !bDebugDrawZones)
	{
		return;
	}

	TArray<const ADDZoneTriggerVolume*> Volumes;
	GatherVolumesForQuery(Volumes);

	for (const ADDZoneTriggerVolume* Volume : Volumes)
	{
		if (Volume == nullptr || Volume->GetZoneBounds() == nullptr)
		{
			continue;
		}

		const UBoxComponent* Box = Volume->GetZoneBounds();
		const FColor Color = Volume->GetZoneWireColor();
		DrawDebugBox(
			World,
			Box->GetComponentLocation(),
			Box->GetScaledBoxExtent(),
			Box->GetComponentQuat(),
			Color,
			false,
			-1.0f,
			0,
			25.0f
		);

		const FString Label = FString::Printf(
			TEXT("%s\n%s"),
			*Volume->GetCanonicalZoneName().ToString(),
			*Volume->GetLocalizedZoneName().ToString()
		);
		DrawDebugString(
			World,
			Box->GetComponentLocation() + FVector(0.0f, 0.0f, 1200.0f),
			Label,
			nullptr,
			Color,
			0.0f,
			true,
			1.25f
		);
	}

	if (GEngine != nullptr)
	{
		if (const APlayerController* PC = World->GetFirstPlayerController())
		{
			const FVector Pos = (PC->GetPawn() != nullptr)
				? PC->GetPawn()->GetActorLocation()
				: ((PC->PlayerCameraManager != nullptr) ? PC->PlayerCameraManager->GetCameraLocation() : FVector::ZeroVector);
			const EDDCorridorZone ActiveZone = GetZoneAtLocation(Pos);
			const FString HudMsg = FString::Printf(
				TEXT("Active Zone: %s (%s) | X=%.1fm Y=%.1fm"),
				*DDZones::GetCanonicalZoneName(ActiveZone).ToString(),
				*GetZoneDisplayName(ActiveZone).ToString(),
				Pos.X / 100.0f,
				Pos.Y / 100.0f
			);
			GEngine->AddOnScreenDebugMessage(9102, 0.0f, FColor(234, 214, 181), HudMsg);
		}
	}
}

TStatId UDDZoneSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UDDZoneSubsystem, STATGROUP_Tickables);
}

bool UDDZoneSubsystem::IsTickable() const
{
	return bDebugDrawZones && !IsTemplate();
}

void UDDZoneSubsystem::RegisterZoneVolume(ADDZoneTriggerVolume* Volume)
{
	if (Volume != nullptr)
	{
		RegisteredVolumes.AddUnique(Volume);
	}
}

void UDDZoneSubsystem::UnregisterZoneVolume(ADDZoneTriggerVolume* Volume)
{
	RegisteredVolumes.Remove(Volume);
}

void UDDZoneSubsystem::NotifyActorZoneOverlapChanged(AActor* Actor)
{
	if (Actor == nullptr)
	{
		return;
	}

	const EDDCorridorZone NewZone = GetZoneAtLocation(Actor->GetActorLocation());
	const TWeakObjectPtr<AActor> ActorKey(Actor);
	const EDDCorridorZone OldZone = CachedActorZones.FindRef(ActorKey);

	if (OldZone != NewZone)
	{
		CachedActorZones.Add(ActorKey, NewZone);
		OnActorZoneChanged.Broadcast(Actor, OldZone, NewZone);

		if (const APawn* Pawn = Cast<APawn>(Actor))
		{
			if (Pawn->IsPlayerControlled())
			{
				UE_LOG(
					LogDonbassDrift,
					Log,
					TEXT("Player entered zone '%s' (%s)"),
					*DDZones::GetCanonicalZoneName(NewZone).ToString(),
					*GetZoneDisplayName(NewZone).ToString()
				);
			}
		}
	}
}

EDDCorridorZone UDDZoneSubsystem::GetZoneAtLocation(const FVector& WorldLocation) const
{
	TArray<const ADDZoneTriggerVolume*> CandidateVolumes;
	GatherVolumesForQuery(CandidateVolumes);

	const ADDZoneTriggerVolume* BestVolume = nullptr;

	for (const ADDZoneTriggerVolume* Volume : CandidateVolumes)
	{
		if (Volume != nullptr && Volume->ContainsLocation(WorldLocation))
		{
			if (BestVolume == nullptr || Volume->GetPriority() > BestVolume->GetPriority())
			{
				BestVolume = Volume;
			}
		}
	}

	return (BestVolume != nullptr) ? BestVolume->GetZoneId() : EDDCorridorZone::None;
}

EDDCorridorZone UDDZoneSubsystem::GetActorZone(const AActor* Actor) const
{
	if (Actor == nullptr)
	{
		return EDDCorridorZone::None;
	}

	return GetZoneAtLocation(Actor->GetActorLocation());
}

ADDZoneTriggerVolume* UDDZoneSubsystem::FindZoneVolume(const EDDCorridorZone Zone) const
{
	for (ADDZoneTriggerVolume* Volume : RegisteredVolumes)
	{
		if (Volume != nullptr && Volume->GetZoneId() == Zone)
		{
			return Volume;
		}
	}

	if (UWorld* World = GetWorld())
	{
		for (TActorIterator<ADDZoneTriggerVolume> It(World); It; ++It)
		{
			if (It->GetZoneId() == Zone)
			{
				return *It;
			}
		}
	}

	return nullptr;
}

FText UDDZoneSubsystem::GetZoneDisplayName(const EDDCorridorZone Zone) const
{
	return FText::FromStringTable(
		DDStringTables::Locations(),
		DDZones::GetLocationStringKey(Zone).ToString()
	);
}

void UDDZoneSubsystem::GatherVolumesForQuery(TArray<const ADDZoneTriggerVolume*>& OutVolumes) const
{
	OutVolumes.Reset();

	if (RegisteredVolumes.Num() > 0)
	{
		for (const ADDZoneTriggerVolume* Volume : RegisteredVolumes)
		{
			if (IsValid(Volume))
			{
				OutVolumes.Add(Volume);
			}
		}
		return;
	}

	if (UWorld* World = GetWorld())
	{
		for (TActorIterator<ADDZoneTriggerVolume> It(World); It; ++It)
		{
			if (IsValid(*It))
			{
				OutVolumes.Add(*It);
			}
		}
	}
}
