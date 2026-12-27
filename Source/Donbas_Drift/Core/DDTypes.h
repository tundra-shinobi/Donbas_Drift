// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "DDTypes.generated.h"

/**
 * Setting-Profile zur Umschaltung zwischen Prototyp-Realnamen (Variante 0)
 * und GTA-Spiegelwelt (Variante 1) gemaess GDD Abschnitt 12.
 */
UENUM(BlueprintType)
enum class EDDSettingVariant : uint8
{
	Variant0_Real UMETA(DisplayName = "Variant 0 (Real Prototype)"),
	Variant1_GTAMirror UMETA(DisplayName = "Variant 1 (GTA Mirror)")
};

/**
 * Sektoren / Trigger-Zonen der 1x1-km Vertical-Slice-Map "Der Korridor" (M1-02).
 */
UENUM(BlueprintType)
enum class EDDCorridorZone : uint8
{
	None UMETA(DisplayName = "Outside / Unknown"),
	Zone_Garrison UMETA(DisplayName = "Sector 1: Garrison Outpost (Zone_Garrison)"),
	Zone_DeathRoad UMETA(DisplayName = "Sector 2: Death Road & Village (Zone_DeathRoad)"),
	Zone_GreyZone UMETA(DisplayName = "Sector 3: Grey Zone & Ruins (Zone_GreyZone)")
};

namespace DDStringTables
{
	inline FName Locations()
	{
		static const FName TableId(TEXT("ST_Locations"));
		return TableId;
	}

	inline FName Factions()
	{
		static const FName TableId(TEXT("ST_Factions"));
		return TableId;
	}

	inline FName UI()
	{
		static const FName TableId(TEXT("ST_UI"));
		return TableId;
	}

	inline FName Dialogues()
	{
		static const FName TableId(TEXT("ST_Dialogues"));
		return TableId;
	}

	inline FString GetVariantFolderName(const EDDSettingVariant Variant)
	{
		switch (Variant)
		{
		case EDDSettingVariant::Variant1_GTAMirror:
			return TEXT("Variant1_GTAMirror");
		case EDDSettingVariant::Variant0_Real:
		default:
			return TEXT("Variant0_Real");
		}
	}
}

namespace DDZones
{
	/** Liefert den kanonischen technischen Zonennamen gemaess Backlog M1-02. */
	inline FName GetCanonicalZoneName(const EDDCorridorZone Zone)
	{
		switch (Zone)
		{
		case EDDCorridorZone::Zone_Garrison:
			return FName(TEXT("Zone_Garrison"));
		case EDDCorridorZone::Zone_DeathRoad:
			return FName(TEXT("Zone_DeathRoad"));
		case EDDCorridorZone::Zone_GreyZone:
			return FName(TEXT("Zone_GreyZone"));
		case EDDCorridorZone::None:
		default:
			return NAME_None;
		}
	}

	/** Liefert den zugehoerigen Key in ST_Locations fuer Switch-Readiness (Variante 0 <-> 1). */
	inline FName GetLocationStringKey(const EDDCorridorZone Zone)
	{
		switch (Zone)
		{
		case EDDCorridorZone::Zone_Garrison:
			return FName(TEXT("LOC_SECTOR_1"));
		case EDDCorridorZone::Zone_DeathRoad:
			return FName(TEXT("LOC_SECTOR_2"));
		case EDDCorridorZone::Zone_GreyZone:
			return FName(TEXT("LOC_SECTOR_3"));
		case EDDCorridorZone::None:
		default:
			return FName(TEXT("LOC_CORRIDOR"));
		}
	}
}
