// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Core/DDTypes.h"
#include "DDSettingProfileSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDDSettingVariantChanged, EDDSettingVariant, NewVariant);

/**
 * Verwaltet die Laufzeit-Umschaltung zwischen Variante 0 (Realer Donbas / Prototyp)
 * und Variante 1 (GTA-Spiegelwelt) ueber entkoppelte UE5 String-Tables.
 */
UCLASS()
class DONBAS_DRIFT_API UDDSettingProfileSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Liefert das aktuell aktive Setting-Profil dieser GameInstance. */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Setting Switch")
	EDDSettingVariant GetActiveVariant() const { return ActiveVariant; }

	/** Schaltet alle registrierten Projekt-String-Tables zur Laufzeit auf das gewuenschte Profil um. */
	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Setting Switch")
	bool SetActiveVariant(EDDSettingVariant NewVariant);

	/** Wechselt zwischen Variant0_Real und Variant1_GTAMirror hin und her. */
	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Setting Switch")
	EDDSettingVariant ToggleVariant();

	/** Loest einen String-Table-Eintrag als lokalisiertes FText-Objekt auf. */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Setting Switch")
	FText ResolveText(FName TableId, const FString& Key) const;

	/** Feuert nach jeder erfolgreichen Profil-Umschaltung (z. B. fuer UI-Refresh oder Decal-Layer). */
	UPROPERTY(BlueprintAssignable, Category = "Donbass Drift|Setting Switch")
	FOnDDSettingVariantChanged OnSettingVariantChanged;

	/**
	 * Statischer Loader fuer FStringTableRegistry (wird sowohl beim Modul-/Editorstart
	 * als auch bei der Laufzeit-Umschaltung verwendet; frei von CDO-Abhaengigkeiten).
	 */
	static bool ApplyVariantToStringTableRegistry(
		EDDSettingVariant InVariant,
		const FString& InRelativeDir = TEXT("Data/StringTables")
	);

	/** Meldet alle vom Projekt verwalteten String-Tables beim Modul-Shutdown sauber ab. */
	static void UnregisterAllProjectStringTables();

	/** Gibt alle aktuell registrierten Projekt-String-Tables im Output Log aus. */
	static void DumpRegisteredStringsToLog();

private:
	EDDSettingVariant ActiveVariant = EDDSettingVariant::Variant0_Real;
};
