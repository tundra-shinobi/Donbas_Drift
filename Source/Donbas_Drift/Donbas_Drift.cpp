// Copyright Donbass Drift Team. All Rights Reserved.

#include "Donbas_Drift.h"
#include "Core/DDProjectSettings.h"
#include "Core/DDTypes.h"
#include "Misc/CoreDelegates.h"
#include "Systems/DDSettingProfileSubsystem.h"

DEFINE_LOG_CATEGORY(LogDonbassDrift);

void FDonbasDriftModule::StartupModule()
{
	// Registriert die String-Tables sofort beim Modulstart mit Standardwerten,
	// damit sie bereits vor OnPostEngineInit im StringTableRegistry existieren.
	UDDSettingProfileSubsystem::ApplyVariantToStringTableRegistry(
		EDDSettingVariant::Variant0_Real,
		TEXT("Data/StringTables")
	);

	// Nach vollstaendiger Engine-/CDO-Initialisierung das konfigurierte Default-Profil anwenden.
	FCoreDelegates::GetOnPostEngineInit().AddLambda([]()
	{
		if (const UDDProjectSettings* Settings = GetDefault<UDDProjectSettings>())
		{
			UDDSettingProfileSubsystem::ApplyVariantToStringTableRegistry(
				Settings->DefaultSettingVariant,
				Settings->StringTablesRelativeDir
			);
		}
	});
}

void FDonbasDriftModule::ShutdownModule()
{
	UDDSettingProfileSubsystem::UnregisterAllProjectStringTables();
}

IMPLEMENT_PRIMARY_GAME_MODULE(FDonbasDriftModule, Donbas_Drift, "Donbas_Drift");
