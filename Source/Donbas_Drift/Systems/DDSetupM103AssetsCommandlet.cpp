// Copyright Donbass Drift Team. All Rights Reserved.

#include "Systems/DDSetupM103AssetsCommandlet.h"
#include "Donbas_Drift.h"

#if WITH_EDITOR
#include "AssetRegistry/AssetRegistryModule.h"
#include "Character/DDCharacterTypes.h"
#include "Engine/DataTable.h"
#include "EnhancedActionKeyMapping.h"
#include "HAL/FileManager.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputCoreTypes.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "InputTriggers.h"
#include "Misc/FileHelper.h"
#include "Misc/PackageName.h"
#include "Misc/Paths.h"
#include "Systems/DDBuildCorridorMapCommandlet.h"
#include "UObject/Package.h"
#include "UObject/SavePackage.h"
#include "UObject/UObjectGlobals.h"
#endif

UDDSetupM103AssetsCommandlet::UDDSetupM103AssetsCommandlet()
{
	IsClient = false;
	IsEditor = true;
	IsServer = false;
	LogToConsole = true;
	HelpDescription = TEXT("Generates M1-03 Enhanced Input actions/contexts, DataTables, and updates L_Corridor_Greybox.");
}

int32 UDDSetupM103AssetsCommandlet::Main(const FString& Params)
{
#if WITH_EDITOR
	auto LoadOrCreatePackage = [](const FString& PackagePath) -> UPackage*
	{
		if (FPackageName::DoesPackageExist(PackagePath))
		{
			if (UPackage* ExistingPkg = LoadPackage(nullptr, *PackagePath, LOAD_None))
			{
				ExistingPkg->FullyLoad();
				return ExistingPkg;
			}
		}

		UPackage* NewPkg = CreatePackage(*PackagePath);
		if (NewPkg != nullptr)
		{
			NewPkg->FullyLoad();
		}
		return NewPkg;
	};

	auto SaveAssetPackage = [](UPackage* Package, UObject* Asset) -> bool
	{
		if (Package == nullptr || Asset == nullptr)
		{
			return false;
		}

		const FString FilePath = FPackageName::LongPackageNameToFilename(
			Package->GetName(),
			FPackageName::GetAssetPackageExtension()
		);
		IFileManager::Get().MakeDirectory(*FPaths::GetPath(FilePath), true);

		FAssetRegistryModule::AssetCreated(Asset);
		Package->MarkPackageDirty();

		FSavePackageArgs SaveArgs;
		SaveArgs.TopLevelFlags = RF_Public | RF_Standalone;
		SaveArgs.SaveFlags = SAVE_NoError;
		SaveArgs.bSlowTask = false;
		SaveArgs.Error = GError;

		return UPackage::SavePackage(Package, Asset, *FilePath, SaveArgs);
	};

	auto CreateOrUpdateBoolAction = [&](const FString& PackagePath, const FString& AssetName) -> UInputAction*
	{
		UPackage* Pkg = LoadOrCreatePackage(PackagePath);
		if (Pkg == nullptr)
		{
			return nullptr;
		}

		UInputAction* Action = FindObject<UInputAction>(Pkg, *AssetName);
		if (Action == nullptr)
		{
			Action = NewObject<UInputAction>(Pkg, *AssetName, RF_Public | RF_Standalone);
		}
		Action->SetFlags(RF_Public | RF_Standalone);
		Action->ValueType = EInputActionValueType::Boolean;

		if (!SaveAssetPackage(Pkg, Action))
		{
			UE_LOG(LogDonbassDrift, Error, TEXT("Failed to save InputAction '%s'."), *PackagePath);
			return nullptr;
		}
		return Action;
	};

	auto CreateOrUpdateDataTableFromCsv = [&](
		const FString& PackagePath,
		const FString& AssetName,
		UScriptStruct* RowStruct,
		const FString& RelativeCsvPath) -> bool
	{
		const FString FullCsvPath = FPaths::Combine(FPaths::ProjectContentDir(), RelativeCsvPath);
		FString CsvContent;
		if (!FFileHelper::LoadFileToString(CsvContent, *FullCsvPath))
		{
			UE_LOG(LogDonbassDrift, Error, TEXT("Missing CSV file '%s'."), *FullCsvPath);
			return false;
		}

		UPackage* Pkg = LoadOrCreatePackage(PackagePath);
		if (Pkg == nullptr)
		{
			return false;
		}

		UDataTable* Table = FindObject<UDataTable>(Pkg, *AssetName);
		if (Table == nullptr)
		{
			Table = NewObject<UDataTable>(Pkg, *AssetName, RF_Public | RF_Standalone);
		}
		Table->SetFlags(RF_Public | RF_Standalone);
		Table->EmptyTable();
		Table->RowStruct = RowStruct;
		const TArray<FString> Problems = Table->CreateTableFromCSVString(CsvContent);
		for (const FString& Problem : Problems)
		{
			UE_LOG(LogDonbassDrift, Warning, TEXT("DataTable '%s' import note: %s"), *AssetName, *Problem);
		}

		return SaveAssetPackage(Pkg, Table);
	};

	auto CopyMappingsFromSourceContext = [](
		UInputMappingContext* TargetContext,
		const UInputMappingContext* SourceContext,
		const bool bIncludeMovementActions)
	{
		if (TargetContext == nullptr || SourceContext == nullptr)
		{
			return;
		}

		const UInputAction* JumpAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/Actions/IA_Jump.IA_Jump"));
		const UInputAction* MoveAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/Actions/IA_Move.IA_Move"));

		for (const FEnhancedActionKeyMapping& SrcMapping : SourceContext->GetMappings())
		{
			if (SrcMapping.Action == nullptr || SrcMapping.Action == JumpAction)
			{
				continue;
			}
			if (!bIncludeMovementActions && SrcMapping.Action == MoveAction)
			{
				continue;
			}

			FEnhancedActionKeyMapping& DestMapping = TargetContext->MapKey(SrcMapping.Action, SrcMapping.Key);
			for (const UInputModifier* SrcMod : SrcMapping.Modifiers)
			{
				if (SrcMod != nullptr)
				{
					DestMapping.Modifiers.Add(DuplicateObject<UInputModifier>(SrcMod, TargetContext));
				}
			}
			for (const UInputTrigger* SrcTrig : SrcMapping.Triggers)
			{
				if (SrcTrig != nullptr)
				{
					DestMapping.Triggers.Add(DuplicateObject<UInputTrigger>(SrcTrig, TargetContext));
				}
			}
		}
	};

	// 1. DataTables aus CSVs generieren / aktualisieren
	if (!CreateOrUpdateDataTableFromCsv(
		TEXT("/Game/Data/Balancing/DT_CharacterMovement"),
		TEXT("DT_CharacterMovement"),
		FDDCharacterMovementRow::StaticStruct(),
		TEXT("Data/Balancing/DT_CharacterMovement.csv")))
	{
		return 1;
	}

	if (!CreateOrUpdateDataTableFromCsv(
		TEXT("/Game/Data/Balancing/DT_InjuryConfig"),
		TEXT("DT_InjuryConfig"),
		FDDInjuryStateRow::StaticStruct(),
		TEXT("Data/Balancing/DT_InjuryConfig.csv")))
	{
		return 1;
	}

	// 2. Neue InputActions fuer M1-03 generieren / aktualisieren
	UInputAction* SprintAction = CreateOrUpdateBoolAction(TEXT("/Game/Input/Actions/IA_Sprint"), TEXT("IA_Sprint"));
	UInputAction* CrouchAction = CreateOrUpdateBoolAction(TEXT("/Game/Input/Actions/IA_Crouch"), TEXT("IA_Crouch"));
	UInputAction* InteractAction = CreateOrUpdateBoolAction(TEXT("/Game/Input/Actions/IA_Interact"), TEXT("IA_Interact"));
	if (SprintAction == nullptr || CrouchAction == nullptr || InteractAction == nullptr)
	{
		return 1;
	}

	const UInputMappingContext* TemplateDefaultIMC = LoadObject<UInputMappingContext>(
		nullptr,
		TEXT("/Game/Input/IMC_Default.IMC_Default")
	);
	const UInputMappingContext* TemplateMouseLookIMC = LoadObject<UInputMappingContext>(
		nullptr,
		TEXT("/Game/Input/IMC_MouseLook.IMC_MouseLook")
	);

	// 3. IMC_DDOnFoot aufbauen (WASD/Stick Move, Mouse/Stick Look, LeftShift Sprint, C/LeftCtrl Crouch, E Interact)
	{
		UPackage* OnFootPkg = LoadOrCreatePackage(TEXT("/Game/Input/IMC_DDOnFoot"));
		if (OnFootPkg == nullptr)
		{
			return 1;
		}

		UInputMappingContext* OnFootIMC = FindObject<UInputMappingContext>(OnFootPkg, TEXT("IMC_DDOnFoot"));
		if (OnFootIMC == nullptr)
		{
			OnFootIMC = NewObject<UInputMappingContext>(OnFootPkg, TEXT("IMC_DDOnFoot"), RF_Public | RF_Standalone);
		}
		OnFootIMC->SetFlags(RF_Public | RF_Standalone);
		OnFootIMC->UnmapAll();

		CopyMappingsFromSourceContext(OnFootIMC, TemplateDefaultIMC, true);
		CopyMappingsFromSourceContext(OnFootIMC, TemplateMouseLookIMC, true);

		OnFootIMC->MapKey(SprintAction, EKeys::LeftShift);
		OnFootIMC->MapKey(SprintAction, EKeys::Gamepad_LeftThumbstick);

		OnFootIMC->MapKey(CrouchAction, EKeys::LeftControl);
		OnFootIMC->MapKey(CrouchAction, EKeys::C);
		OnFootIMC->MapKey(CrouchAction, EKeys::Gamepad_RightThumbstick);

		OnFootIMC->MapKey(InteractAction, EKeys::E);
		OnFootIMC->MapKey(InteractAction, EKeys::Gamepad_FaceButton_Left);

		if (!SaveAssetPackage(OnFootPkg, OnFootIMC))
		{
			UE_LOG(LogDonbassDrift, Error, TEXT("Failed to save IMC_DDOnFoot."));
			return 1;
		}
	}

	// 4. IMC_DDInVehicle aufbauen (360-Grad Kamera-Look + [E] Aussteigen; Basis fuer M1-04 Chaos Vehicles)
	{
		UPackage* InVehPkg = LoadOrCreatePackage(TEXT("/Game/Input/IMC_DDInVehicle"));
		if (InVehPkg == nullptr)
		{
			return 1;
		}

		UInputMappingContext* InVehIMC = FindObject<UInputMappingContext>(InVehPkg, TEXT("IMC_DDInVehicle"));
		if (InVehIMC == nullptr)
		{
			InVehIMC = NewObject<UInputMappingContext>(InVehPkg, TEXT("IMC_DDInVehicle"), RF_Public | RF_Standalone);
		}
		InVehIMC->SetFlags(RF_Public | RF_Standalone);
		InVehIMC->UnmapAll();

		CopyMappingsFromSourceContext(InVehIMC, TemplateDefaultIMC, false);
		CopyMappingsFromSourceContext(InVehIMC, TemplateMouseLookIMC, false);

		InVehIMC->MapKey(InteractAction, EKeys::E);
		InVehIMC->MapKey(InteractAction, EKeys::Gamepad_FaceButton_Left);

		if (!SaveAssetPackage(InVehPkg, InVehIMC))
		{
			UE_LOG(LogDonbassDrift, Error, TEXT("Failed to save IMC_DDInVehicle."));
			return 1;
		}
	}

	// 5. L_Corridor_Greybox mit ADDGameMode und den 4-Tuer-Testfahrzeugen aktualisieren
	UDDBuildCorridorMapCommandlet* MapBuilderCmd = NewObject<UDDBuildCorridorMapCommandlet>(GetTransientPackage());
	const int32 MapResult = MapBuilderCmd->Main(Params);
	if (MapResult != 0)
	{
		return MapResult;
	}

	UE_LOG(LogDonbassDrift, Display, TEXT("DDSetupM103Assets: All M1-03 assets and L_Corridor_Greybox updated cleanly."));
	return 0;
#else
	(void)Params;
	return 1;
#endif
}
