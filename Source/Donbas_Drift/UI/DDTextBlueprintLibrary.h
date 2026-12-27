// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Core/DDTypes.h"
#include "DDTextBlueprintLibrary.generated.h"

/**
 * Blueprint- und UMG-Hilfsfunktionen fuer den typsicheren Zugriff auf die Switch-Readiness String-Tables.
 */
UCLASS()
class DONBAS_DRIFT_API UDDTextBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Liefert einen Ortsnamen aus ST_Locations (z. B. LOC_REGION, LOC_HUB, LOC_ROAD). */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Text")
	static FText GetLocationText(FName Key);

	/** Liefert einen Fraktions-/Laendernamen aus ST_Factions (z. B. FAC_OCCUPIER, FAC_DEFENDER). */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Text")
	static FText GetFactionText(FName Key);

	/** Liefert einen UI-/Stempel-Text aus ST_UI (z. B. UI_GAME_TITLE, UI_STAMP_ZERO). */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Text")
	static FText GetUIText(FName Key);

	/** Liefert das aktive Setting-Profil aus dem UDDSettingProfileSubsystem. */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Setting Switch", meta = (WorldContext = "WorldContextObject"))
	static EDDSettingVariant GetActiveSettingVariant(const UObject* WorldContextObject);

	/** Schaltet das Setting-Profil zur Laufzeit um (Variant0_Real <-> Variant1_GTAMirror). */
	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Setting Switch", meta = (WorldContext = "WorldContextObject"))
	static bool SetActiveSettingVariant(const UObject* WorldContextObject, EDDSettingVariant NewVariant);
};
