// Copyright Donbass Drift Team. All Rights Reserved.

#include "Systems/DDSetupM104AssetsCommandlet.h"
#include "Donbas_Drift.h"

#if WITH_EDITOR
#include "AssetRegistry/AssetRegistryModule.h"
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
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Systems/DDBuildCorridorMapCommandlet.h"
#include "UObject/Package.h"
#include "UObject/SavePackage.h"
#include "UObject/UObjectGlobals.h"
#include "Vehicles/DDVehicleTypes.h"
#endif

UDDSetupM104AssetsCommandlet::UDDSetupM104AssetsCommandlet()
{
	IsClient = false;
	IsEditor = true;
	IsServer = false;
	LogToConsole = true;
	HelpDescription = TEXT("Generates M1-04 Chaos Vehicle DataTable, PhysicalMaterials, Enhanced Input actions/IMC, and updates L_Corridor_Greybox.");
}

int32 UDDSetupM104AssetsCommandlet::Main(const FString& Params)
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

	auto CreateOrUpdateInputAction = [&](
		const FString& PackagePath,
		const FString& AssetName,
		const EInputActionValueType ValueType) -> UInputAction*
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
		Action->ValueType = ValueType;

		if (!SaveAssetPackage(Pkg, Action))
		{
			UE_LOG(LogDonbassDrift, Error, TEXT("Failed to save InputAction '%s'."), *PackagePath);
			return nullptr;
		}
		return Action;
	};

	auto CreateOrUpdatePhysicalMaterial = [&](
		const FString& PackagePath,
		const FString& AssetName,
		const float Friction,
		const float Restitution) -> UPhysicalMaterial*
	{
		UPackage* Pkg = LoadOrCreatePackage(PackagePath);
		if (Pkg == nullptr)
		{
			return nullptr;
		}

		UPhysicalMaterial* PhysMat = FindObject<UPhysicalMaterial>(Pkg, *AssetName);
		if (PhysMat == nullptr)
		{
			PhysMat = NewObject<UPhysicalMaterial>(Pkg, *AssetName, RF_Public | RF_Standalone);
		}
		PhysMat->SetFlags(RF_Public | RF_Standalone);
		PhysMat->Friction = Friction;
		PhysMat->StaticFriction = Friction;
		PhysMat->Restitution = Restitution;

		if (!SaveAssetPackage(Pkg, PhysMat))
		{
			UE_LOG(LogDonbassDrift, Error, TEXT("Failed to save PhysicalMaterial '%s'."), *PackagePath);
			return nullptr;
		}
		return PhysMat;
	};

	// 1. DT_VehicleConfig aus CSV generieren / aktualisieren
	{
		const FString FullCsvPath = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Data/Balancing/DT_VehicleConfig.csv"));
		FString CsvContent;
		if (!FFileHelper::LoadFileToString(CsvContent, *FullCsvPath))
		{
			UE_LOG(LogDonbassDrift, Error, TEXT("Missing CSV file '%s'."), *FullCsvPath);
			return 1;
		}

		UPackage* TablePkg = LoadOrCreatePackage(TEXT("/Game/Data/Balancing/DT_VehicleConfig"));
		if (TablePkg == nullptr)
		{
			return 1;
		}

		UDataTable* VehicleTable = FindObject<UDataTable>(TablePkg, TEXT("DT_VehicleConfig"));
		if (VehicleTable == nullptr)
		{
			VehicleTable = NewObject<UDataTable>(TablePkg, TEXT("DT_VehicleConfig"), RF_Public | RF_Standalone);
		}
		VehicleTable->SetFlags(RF_Public | RF_Standalone);
		VehicleTable->RowStruct = FDDVehicleConfigRow::StaticStruct();
		VehicleTable->EmptyTable();

		const TArray<FString> Problems = VehicleTable->CreateTableFromCSVString(CsvContent);
		for (const FString& Problem : Problems)
		{
			UE_LOG(LogDonbassDrift, Error, TEXT("DT_VehicleConfig CSV import problem: %s"), *Problem);
		}
		if (!Problems.IsEmpty() || !SaveAssetPackage(TablePkg, VehicleTable))
		{
			return 1;
		}
	}

	// 2. UPhysicalMaterials fuer Asphalt vs. tiefen Rasputiza-Schlamm erzeugen
	UPhysicalMaterial* AsphaltPhysMat = CreateOrUpdatePhysicalMaterial(
		TEXT("/Game/Data/Physics/PM_DDAsphalt"),
		TEXT("PM_DDAsphalt"),
		1.00f,
		0.10f
	);
	UPhysicalMaterial* MudPhysMat = CreateOrUpdatePhysicalMaterial(
		TEXT("/Game/Data/Physics/PM_DDMud"),
		TEXT("PM_DDMud"),
		0.48f,
		0.02f
	);
	if (AsphaltPhysMat == nullptr || MudPhysMat == nullptr)
	{
		return 1;
	}

	// 3. Fahrzeug-InputActions erzeugen
	UInputAction* ThrottleAction = CreateOrUpdateInputAction(
		TEXT("/Game/Input/Actions/IA_VehicleThrottle"),
		TEXT("IA_VehicleThrottle"),
		EInputActionValueType::Axis1D
	);
	UInputAction* BrakeAction = CreateOrUpdateInputAction(
		TEXT("/Game/Input/Actions/IA_VehicleBrake"),
		TEXT("IA_VehicleBrake"),
		EInputActionValueType::Axis1D
	);
	UInputAction* SteerAction = CreateOrUpdateInputAction(
		TEXT("/Game/Input/Actions/IA_VehicleSteer"),
		TEXT("IA_VehicleSteer"),
		EInputActionValueType::Axis1D
	);
	UInputAction* HandbrakeAction = CreateOrUpdateInputAction(
		TEXT("/Game/Input/Actions/IA_VehicleHandbrake"),
		TEXT("IA_VehicleHandbrake"),
		EInputActionValueType::Boolean
	);
	UInputAction* EngineToggleAction = CreateOrUpdateInputAction(
		TEXT("/Game/Input/Actions/IA_VehicleEngineToggle"),
		TEXT("IA_VehicleEngineToggle"),
		EInputActionValueType::Boolean
	);
	UInputAction* HeadlightsAction = CreateOrUpdateInputAction(
		TEXT("/Game/Input/Actions/IA_VehicleHeadlights"),
		TEXT("IA_VehicleHeadlights"),
		EInputActionValueType::Boolean
	);
	UInputAction* InteractAction = LoadObject<UInputAction>(
		nullptr,
		TEXT("/Game/Input/Actions/IA_Interact.IA_Interact")
	);
	if (InteractAction == nullptr)
	{
		InteractAction = CreateOrUpdateInputAction(
			TEXT("/Game/Input/Actions/IA_Interact"),
			TEXT("IA_Interact"),
			EInputActionValueType::Boolean
		);
	}

	if (ThrottleAction == nullptr || BrakeAction == nullptr || SteerAction == nullptr
		|| HandbrakeAction == nullptr || EngineToggleAction == nullptr || HeadlightsAction == nullptr
		|| InteractAction == nullptr)
	{
		return 1;
	}

	// 4. IMC_DDInVehicle aktualisieren (360-Grad Kamera + komplette Chaos-Fahrzeugsteuerung)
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

		// 360-Grad Kamera-Look aus Template-IMCs uebernehmen (ohne Jump/OnFoot-Move)
		const UInputMappingContext* TemplateDefaultIMC = LoadObject<UInputMappingContext>(
			nullptr,
			TEXT("/Game/Input/IMC_Default.IMC_Default")
		);
		const UInputMappingContext* TemplateMouseLookIMC = LoadObject<UInputMappingContext>(
			nullptr,
			TEXT("/Game/Input/IMC_MouseLook.IMC_MouseLook")
		);
		const UInputAction* JumpAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/Actions/IA_Jump.IA_Jump"));
		const UInputAction* MoveAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/Actions/IA_Move.IA_Move"));

		auto CopyLookMappings = [&](const UInputMappingContext* SourceContext)
		{
			if (SourceContext == nullptr)
			{
				return;
			}
			for (const FEnhancedActionKeyMapping& SrcMapping : SourceContext->GetMappings())
			{
				if (SrcMapping.Action == nullptr || SrcMapping.Action == JumpAction || SrcMapping.Action == MoveAction)
				{
					continue;
				}
				FEnhancedActionKeyMapping& DestMapping = InVehIMC->MapKey(SrcMapping.Action, SrcMapping.Key);
				for (const UInputModifier* SrcMod : SrcMapping.Modifiers)
				{
					if (SrcMod != nullptr)
					{
						DestMapping.Modifiers.Add(DuplicateObject<UInputModifier>(SrcMod, InVehIMC));
					}
				}
				for (const UInputTrigger* SrcTrig : SrcMapping.Triggers)
				{
					if (SrcTrig != nullptr)
					{
						DestMapping.Triggers.Add(DuplicateObject<UInputTrigger>(SrcTrig, InVehIMC));
					}
				}
			}
		};

		CopyLookMappings(TemplateDefaultIMC);
		CopyLookMappings(TemplateMouseLookIMC);

		// Gasgeben: W, Pfeil-Hoch, Gamepad Right Trigger
		InVehIMC->MapKey(ThrottleAction, EKeys::W);
		InVehIMC->MapKey(ThrottleAction, EKeys::Up);
		InVehIMC->MapKey(ThrottleAction, EKeys::Gamepad_RightTriggerAxis);

		// Bremsen / Rueckwaertsgang: S, Pfeil-Runter, Gamepad Left Trigger
		InVehIMC->MapKey(BrakeAction, EKeys::S);
		InVehIMC->MapKey(BrakeAction, EKeys::Down);
		InVehIMC->MapKey(BrakeAction, EKeys::Gamepad_LeftTriggerAxis);

		// Lenkung: A/Pfeil-Links (-1.0) & D/Pfeil-Rechts (+1.0) & Gamepad Left Stick X
		{
			FEnhancedActionKeyMapping& SteerLeftA = InVehIMC->MapKey(SteerAction, EKeys::A);
			SteerLeftA.Modifiers.Add(NewObject<UInputModifierNegate>(InVehIMC));

			FEnhancedActionKeyMapping& SteerLeftArrow = InVehIMC->MapKey(SteerAction, EKeys::Left);
			SteerLeftArrow.Modifiers.Add(NewObject<UInputModifierNegate>(InVehIMC));
		}
		InVehIMC->MapKey(SteerAction, EKeys::D);
		InVehIMC->MapKey(SteerAction, EKeys::Right);
		InVehIMC->MapKey(SteerAction, EKeys::Gamepad_LeftX);

		// Handbremse: SpaceBar & Gamepad A/Cross
		InVehIMC->MapKey(HandbrakeAction, EKeys::SpaceBar);
		InVehIMC->MapKey(HandbrakeAction, EKeys::Gamepad_FaceButton_Bottom);

		// Motor an/aus (Stealth): [M] & Gamepad DPad Down
		InVehIMC->MapKey(EngineToggleAction, EKeys::M);
		InVehIMC->MapKey(EngineToggleAction, EKeys::Gamepad_DPad_Down);

		// Scheinwerfer an/aus: [L] & Gamepad DPad Up
		InVehIMC->MapKey(HeadlightsAction, EKeys::L);
		InVehIMC->MapKey(HeadlightsAction, EKeys::Gamepad_DPad_Up);

		// Aussteigen: [E] & Gamepad X/Square
		InVehIMC->MapKey(InteractAction, EKeys::E);
		InVehIMC->MapKey(InteractAction, EKeys::Gamepad_FaceButton_Left);

		if (!SaveAssetPackage(InVehPkg, InVehIMC))
		{
			UE_LOG(LogDonbassDrift, Error, TEXT("Failed to save IMC_DDInVehicle."));
			return 1;
		}
	}

	// 5. L_Corridor_Greybox mit Buchanka, KamAZ-6x6, Bodenwellen und Schlamm-Zonen aktualisieren
	UDDBuildCorridorMapCommandlet* MapBuilderCmd = NewObject<UDDBuildCorridorMapCommandlet>(GetTransientPackage());
	const int32 MapResult = MapBuilderCmd->Main(Params);
	if (MapResult != 0)
	{
		return MapResult;
	}

	UE_LOG(LogDonbassDrift, Display, TEXT("DDSetupM104Assets: All M1-04 Chaos Vehicle assets and L_Corridor_Greybox updated cleanly."));
	return 0;
#else
	(void)Params;
	return 1;
#endif
}
