// Copyright Donbass Drift Team. All Rights Reserved.

#include "UI/DDTextBlueprintLibrary.h"
#include "Core/DDProjectSettings.h"
#include "Engine/GameInstance.h"
#include "Internationalization/Text.h"
#include "Kismet/GameplayStatics.h"
#include "Systems/DDSettingProfileSubsystem.h"

FText UDDTextBlueprintLibrary::GetLocationText(const FName Key)
{
	return FText::FromStringTable(DDStringTables::Locations(), Key.ToString());
}

FText UDDTextBlueprintLibrary::GetFactionText(const FName Key)
{
	return FText::FromStringTable(DDStringTables::Factions(), Key.ToString());
}

FText UDDTextBlueprintLibrary::GetUIText(const FName Key)
{
	return FText::FromStringTable(DDStringTables::UI(), Key.ToString());
}

EDDSettingVariant UDDTextBlueprintLibrary::GetActiveSettingVariant(const UObject* WorldContextObject)
{
	if (const UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(WorldContextObject))
	{
		if (const UDDSettingProfileSubsystem* Subsystem = GameInstance->GetSubsystem<UDDSettingProfileSubsystem>())
		{
			return Subsystem->GetActiveVariant();
		}
	}

	const UDDProjectSettings* Settings = GetDefault<UDDProjectSettings>();
	return (Settings != nullptr) ? Settings->DefaultSettingVariant : EDDSettingVariant::Variant0_Real;
}

bool UDDTextBlueprintLibrary::SetActiveSettingVariant(const UObject* WorldContextObject, const EDDSettingVariant NewVariant)
{
	if (const UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(WorldContextObject))
	{
		if (UDDSettingProfileSubsystem* Subsystem = GameInstance->GetSubsystem<UDDSettingProfileSubsystem>())
		{
			return Subsystem->SetActiveVariant(NewVariant);
		}
	}

	return UDDSettingProfileSubsystem::ApplyVariantToStringTableRegistry(NewVariant);
}
