// Copyright Donbass Drift Team. All Rights Reserved.

#include "Systems/DDZoneTriggerVolume.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "Internationalization/Text.h"
#include "Systems/DDZoneSubsystem.h"

ADDZoneTriggerVolume::ADDZoneTriggerVolume()
{
	PrimaryActorTick.bCanEverTick = false;

	ZoneBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("ZoneBounds"));
	SetRootComponent(ZoneBounds);

	ZoneBounds->InitBoxExtent(FVector(10000.0f, 10000.0f, 5000.0f));
	ZoneBounds->SetLineThickness(12.0f);
	ZoneBounds->ShapeColor = ZoneWireColor;

	ZoneBounds->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ZoneBounds->SetCollisionObjectType(ECC_WorldStatic);
	ZoneBounds->SetCollisionResponseToAllChannels(ECR_Ignore);
	ZoneBounds->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	ZoneBounds->SetCollisionResponseToChannel(ECC_Vehicle, ECR_Overlap);
	ZoneBounds->SetGenerateOverlapEvents(true);
	ZoneBounds->SetHiddenInGame(true);
}

void ADDZoneTriggerVolume::BeginPlay()
{
	Super::BeginPlay();

	if (ZoneBounds != nullptr)
	{
		ZoneBounds->OnComponentBeginOverlap.AddDynamic(this, &ADDZoneTriggerVolume::HandleBeginOverlap);
		ZoneBounds->OnComponentEndOverlap.AddDynamic(this, &ADDZoneTriggerVolume::HandleEndOverlap);
	}

	if (const UWorld* World = GetWorld())
	{
		if (UDDZoneSubsystem* ZoneSubsystem = World->GetSubsystem<UDDZoneSubsystem>())
		{
			ZoneSubsystem->RegisterZoneVolume(this);
		}
	}
}

void ADDZoneTriggerVolume::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (const UWorld* World = GetWorld())
	{
		if (UDDZoneSubsystem* ZoneSubsystem = World->GetSubsystem<UDDZoneSubsystem>())
		{
			ZoneSubsystem->UnregisterZoneVolume(this);
		}
	}

	Super::EndPlay(EndPlayReason);
}

#if WITH_EDITOR
void ADDZoneTriggerVolume::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (ZoneBounds != nullptr)
	{
		ZoneBounds->ShapeColor = ZoneWireColor;
	}

	const FName CanonicalTag = GetCanonicalZoneName();
	if (!CanonicalTag.IsNone())
	{
		Tags.AddUnique(CanonicalTag);
	}
}
#endif

void ADDZoneTriggerVolume::ConfigureZone(
	const EDDCorridorZone InZoneId,
	const FVector& InBoxExtentCm,
	const int32 InPriority,
	const FColor& InWireColor)
{
	ZoneId = InZoneId;
	Priority = InPriority;
	ZoneWireColor = InWireColor;

	if (ZoneBounds != nullptr)
	{
		ZoneBounds->SetBoxExtent(InBoxExtentCm, true);
		ZoneBounds->ShapeColor = ZoneWireColor;
	}

	Tags.Reset();
	const FName CanonicalTag = GetCanonicalZoneName();
	if (!CanonicalTag.IsNone())
	{
		Tags.AddUnique(CanonicalTag);
	}
}

bool ADDZoneTriggerVolume::ContainsLocation(const FVector& WorldLocation) const
{
	if (ZoneBounds == nullptr)
	{
		return false;
	}

	const FVector LocalPos = ZoneBounds->GetComponentTransform().InverseTransformPositionNoScale(WorldLocation);
	const FVector ScaledExtent = ZoneBounds->GetScaledBoxExtent();

	return FMath::Abs(LocalPos.X) <= ScaledExtent.X
		&& FMath::Abs(LocalPos.Y) <= ScaledExtent.Y
		&& FMath::Abs(LocalPos.Z) <= ScaledExtent.Z;
}

FText ADDZoneTriggerVolume::GetLocalizedZoneName() const
{
	return FText::FromStringTable(
		DDStringTables::Locations(),
		DDZones::GetLocationStringKey(ZoneId).ToString()
	);
}

void ADDZoneTriggerVolume::HandleBeginOverlap(
	UPrimitiveComponent* /*OverlappedComponent*/,
	AActor* OtherActor,
	UPrimitiveComponent* /*OtherComp*/,
	int32 /*OtherBodyIndex*/,
	bool /*bFromSweep*/,
	const FHitResult& /*SweepResult*/)
{
	if (OtherActor == nullptr || OtherActor == this)
	{
		return;
	}

	if (const UWorld* World = GetWorld())
	{
		if (UDDZoneSubsystem* ZoneSubsystem = World->GetSubsystem<UDDZoneSubsystem>())
		{
			ZoneSubsystem->NotifyActorZoneOverlapChanged(OtherActor);
		}
	}
}

void ADDZoneTriggerVolume::HandleEndOverlap(
	UPrimitiveComponent* /*OverlappedComponent*/,
	AActor* OtherActor,
	UPrimitiveComponent* /*OtherComp*/,
	int32 /*OtherBodyIndex*/)
{
	if (OtherActor == nullptr || OtherActor == this)
	{
		return;
	}

	if (const UWorld* World = GetWorld())
	{
		if (UDDZoneSubsystem* ZoneSubsystem = World->GetSubsystem<UDDZoneSubsystem>())
		{
			ZoneSubsystem->NotifyActorZoneOverlapChanged(OtherActor);
		}
	}
}
