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
