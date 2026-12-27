// Copyright Donbass Drift Team. All Rights Reserved.

#include "Systems/DDSettingProfileSubsystem.h"
#include "Core/DDProjectSettings.h"
#include "Donbas_Drift.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "HAL/IConsoleManager.h"
#include "Internationalization/StringTableCore.h"
#include "Internationalization/StringTableRegistry.h"
#include "Internationalization/Text.h"
#include "Kismet/KismetStringTableLibrary.h"
#include "Misc/Paths.h"

namespace
{
	struct FDDStringTableDescriptor
	{
		FName TableId;
		const TCHAR* Namespace;
		const TCHAR* CsvFileName;
	};

	TArray<FDDStringTableDescriptor> GetManagedStringTableDescriptors()
	{
		return {
			{ DDStringTables::Locations(), TEXT("DD.Locations"), TEXT("ST_Locations.csv") },
			{ DDStringTables::Factions(),  TEXT("DD.Factions"),  TEXT("ST_Factions.csv") },
			{ DDStringTables::UI(),        TEXT("DD.UI"),        TEXT("ST_UI.csv") }
		};
	}

	EDDSettingVariant GLastAppliedEditorVariant = EDDSettingVariant::Variant0_Real;

	void ApplyVariantViaConsole(const EDDSettingVariant TargetVariant)
	{
		bool bHandledBySubsystem = false;

		if (GEngine != nullptr)
		{
			for (const FWorldContext& Context : GEngine->GetWorldContexts())
			{
				if (Context.OwningGameInstance != nullptr)
				{
					if (UDDSettingProfileSubsystem* Subsystem = Context.OwningGameInstance->GetSubsystem<UDDSettingProfileSubsystem>())
					{
						Subsystem->SetActiveVariant(TargetVariant);
						bHandledBySubsystem = true;
					}
				}
			}
		}

		if (!bHandledBySubsystem)
		{
			const UDDProjectSettings* Settings = GetDefault<UDDProjectSettings>();
			const FString RelativeDir = (Settings != nullptr && !Settings->StringTablesRelativeDir.IsEmpty())
				? Settings->StringTablesRelativeDir
				: FString(TEXT("Data/StringTables"));

			UDDSettingProfileSubsystem::ApplyVariantToStringTableRegistry(TargetVariant, RelativeDir);
		}
	}

	FAutoConsoleCommand GSetSettingVariantCmd(
		TEXT("dd.SetSettingVariant"),
		TEXT("Schaltet das aktive Setting-Profil um: 0 = Variant0_Real, 1 = Variant1_GTAMirror."),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
		{
			if (Args.Num() < 1)
			{
				UE_LOG(LogDonbassDrift, Warning, TEXT("Usage: dd.SetSettingVariant <0|1>"));
				return;
			}

			const int32 RawValue = FCString::Atoi(*Args[0]);
			const EDDSettingVariant TargetVariant = (RawValue == 1)
				? EDDSettingVariant::Variant1_GTAMirror
				: EDDSettingVariant::Variant0_Real;

			ApplyVariantViaConsole(TargetVariant);
		})
	);

	FAutoConsoleCommand GToggleSettingVariantCmd(
		TEXT("dd.ToggleSettingVariant"),
		TEXT("Wechselt zwischen Variant0_Real (0) und Variant1_GTAMirror (1)."),
		FConsoleCommandDelegate::CreateLambda([]()
		{
			const EDDSettingVariant NextVariant = (GLastAppliedEditorVariant == EDDSettingVariant::Variant0_Real)
				? EDDSettingVariant::Variant1_GTAMirror
				: EDDSettingVariant::Variant0_Real;

			ApplyVariantViaConsole(NextVariant);
		})
	);

	FAutoConsoleCommand GDumpSettingStringsCmd(
		TEXT("dd.DumpSettingStrings"),
		TEXT("Gibt alle Schluessel und Werte aus ST_Locations, ST_Factions und ST_UI im Output Log aus."),
		FConsoleCommandDelegate::CreateLambda([]()
		{
			UDDSettingProfileSubsystem::DumpRegisteredStringsToLog();
		})
	);
}

void UDDSettingProfileSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	const UDDProjectSettings* Settings = GetDefault<UDDProjectSettings>();
	const EDDSettingVariant InitialVariant = (Settings != nullptr)
		? Settings->DefaultSettingVariant
		: EDDSettingVariant::Variant0_Real;
	const FString RelativeDir = (Settings != nullptr && !Settings->StringTablesRelativeDir.IsEmpty())
		? Settings->StringTablesRelativeDir
		: FString(TEXT("Data/StringTables"));

	ActiveVariant = InitialVariant;
	ApplyVariantToStringTableRegistry(ActiveVariant, RelativeDir);
}

bool UDDSettingProfileSubsystem::SetActiveVariant(const EDDSettingVariant NewVariant)
{
	const UDDProjectSettings* Settings = GetDefault<UDDProjectSettings>();
	const FString RelativeDir = (Settings != nullptr && !Settings->StringTablesRelativeDir.IsEmpty())
		? Settings->StringTablesRelativeDir
		: FString(TEXT("Data/StringTables"));

	const bool bSuccess = ApplyVariantToStringTableRegistry(NewVariant, RelativeDir);
	if (bSuccess)
	{
		const bool bChanged = (ActiveVariant != NewVariant);
		ActiveVariant = NewVariant;
		if (bChanged)
		{
			OnSettingVariantChanged.Broadcast(ActiveVariant);
		}
	}

	return bSuccess;
}

EDDSettingVariant UDDSettingProfileSubsystem::ToggleVariant()
{
	const EDDSettingVariant NextVariant = (ActiveVariant == EDDSettingVariant::Variant0_Real)
		? EDDSettingVariant::Variant1_GTAMirror
		: EDDSettingVariant::Variant0_Real;

	SetActiveVariant(NextVariant);
	return ActiveVariant;
}

FText UDDSettingProfileSubsystem::ResolveText(const FName TableId, const FString& Key) const
{
	return FText::FromStringTable(TableId, Key);
}

bool UDDSettingProfileSubsystem::ApplyVariantToStringTableRegistry(
	const EDDSettingVariant InVariant,
	const FString& InRelativeDir)
{
	const FString EffectiveRelDir = InRelativeDir.IsEmpty() ? FString(TEXT("Data/StringTables")) : InRelativeDir;
	const FString VariantFolder = DDStringTables::GetVariantFolderName(InVariant);
	const FString VariantBaseDir = FPaths::Combine(FPaths::ProjectContentDir(), EffectiveRelDir, VariantFolder);

	bool bAllSucceeded = true;

	for (const FDDStringTableDescriptor& Descriptor : GetManagedStringTableDescriptors())
	{
		FStringTablePtr Table = FStringTableRegistry::Get().FindMutableStringTable(Descriptor.TableId);
		if (!Table.IsValid())
		{
			FStringTableRef NewTable = FStringTable::NewStringTable();
			NewTable->SetNamespace(Descriptor.Namespace);
			FStringTableRegistry::Get().RegisterStringTable(Descriptor.TableId, NewTable);
			Table = NewTable;
		}
		else
		{
			Table->ClearSourceStrings();
			Table->ClearMetaData();
		}

		const FString CsvFilePath = FPaths::Combine(VariantBaseDir, Descriptor.CsvFileName);
		if (!FPaths::FileExists(CsvFilePath))
		{
			UE_LOG(
				LogDonbassDrift,
				Error,
				TEXT("Missing StringTable CSV for '%s': %s"),
				*Descriptor.TableId.ToString(),
				*CsvFilePath
			);
			bAllSucceeded = false;
			continue;
		}

		if (!Table->ImportStringsFromCSVFile(CsvFilePath))
		{
			UE_LOG(
				LogDonbassDrift,
				Error,
				TEXT("Failed to import StringTable CSV for '%s' from: %s"),
				*Descriptor.TableId.ToString(),
				*CsvFilePath
			);
			bAllSucceeded = false;
		}
	}

	if (bAllSucceeded)
	{
		GLastAppliedEditorVariant = InVariant;
		UE_LOG(
			LogDonbassDrift,
			Log,
			TEXT("Applied Setting Profile '%s' from '%s'."),
			*VariantFolder,
			*VariantBaseDir
		);
	}

	return bAllSucceeded;
}

void UDDSettingProfileSubsystem::UnregisterAllProjectStringTables()
{
	for (const FDDStringTableDescriptor& Descriptor : GetManagedStringTableDescriptors())
	{
		FStringTableRegistry::Get().UnregisterStringTable(Descriptor.TableId);
	}
}

void UDDSettingProfileSubsystem::DumpRegisteredStringsToLog()
{
	UE_LOG(
		LogDonbassDrift,
		Display,
		TEXT("=== Donbass Drift StringTables (Active Profile: %s) ==="),
		*DDStringTables::GetVariantFolderName(GLastAppliedEditorVariant)
	);

	for (const FDDStringTableDescriptor& Descriptor : GetManagedStringTableDescriptors())
	{
		const TArray<FString> Keys = UKismetStringTableLibrary::GetKeysFromStringTable(Descriptor.TableId);
		UE_LOG(LogDonbassDrift, Display, TEXT("[%s] (%d entries)"), *Descriptor.TableId.ToString(), Keys.Num());

		for (const FString& Key : Keys)
		{
			const FString Value = UKismetStringTableLibrary::GetTableEntrySourceString(Descriptor.TableId, Key);
			UE_LOG(LogDonbassDrift, Display, TEXT("  %s = \"%s\""), *Key, *Value);
		}
	}
}
