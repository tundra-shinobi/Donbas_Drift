// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "Core/DDTypes.h"
#include "DDProjectSettings.generated.h"

/**
 * Projektweite Konfiguration fuer Donbass Drift (Project Settings -> Game -> Donbass Drift).
 */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Donbass Drift"))
class DONBAS_DRIFT_API UDDProjectSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UDDProjectSettings();

	/** Aktives Standard-Setting-Profil beim Spiel- und Editorstart. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Setting Switch")
	EDDSettingVariant DefaultSettingVariant = EDDSettingVariant::Variant0_Real;

	/** Relativer Ordnerpfad unter Content/, in dem die Varianten-CSV-StringTables liegen. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Setting Switch")
	FString StringTablesRelativeDir = TEXT("Data/StringTables");
};
