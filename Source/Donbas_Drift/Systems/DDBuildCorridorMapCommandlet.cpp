// Copyright Donbass Drift Team. All Rights Reserved.

#include "Systems/DDBuildCorridorMapCommandlet.h"
#include "Donbas_Drift.h"

#if WITH_EDITOR
#include "Core/DDGameMode.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/WorldSettings.h"
#include "HAL/FileManager.h"
#include "Misc/PackageName.h"
#include "Misc/Paths.h"
#include "Systems/DDCorridorGreyboxBuilder.h"
#include "UObject/Package.h"
#include "UObject/SavePackage.h"
#include "UObject/UObjectGlobals.h"
#endif

UDDBuildCorridorMapCommandlet::UDDBuildCorridorMapCommandlet()
{
	IsClient = false;
	IsEditor = true;
	IsServer = false;
	LogToConsole = true;
	HelpDescription = TEXT("Generates or updates /Game/Maps/L_Corridor_Greybox.umap (1x1-km 3-sector greybox).");
}

int32 UDDBuildCorridorMapCommandlet::Main(const FString& /*Params*/)
{
#if WITH_EDITOR
	const FString MapPackageName = TEXT("/Game/Maps/L_Corridor_Greybox");
	const FString MapFilePath = FPackageName::LongPackageNameToFilename(
		MapPackageName,
		FPackageName::GetMapPackageExtension()
	);

	IFileManager::Get().MakeDirectory(*FPaths::GetPath(MapFilePath), true);

	UPackage* MapPackage = nullptr;
	UWorld* TargetWorld = nullptr;
	bool bCreatedFreshWorld = false;

	if (FPackageName::DoesPackageExist(MapPackageName))
	{
		MapPackage = LoadPackage(nullptr, *MapPackageName, LOAD_None);
		if (MapPackage != nullptr)
		{
			TargetWorld = UWorld::FindWorldInPackage(MapPackage);
		}
	}

	if (TargetWorld != nullptr)
	{
		TargetWorld->AddToRoot();
		if (!TargetWorld->bIsWorldInitialized)
		{
			TargetWorld->InitWorld();
		}
	}
	else
	{
		MapPackage = CreatePackage(*MapPackageName);
		if (MapPackage == nullptr)
		{
			UE_LOG(LogDonbassDrift, Error, TEXT("DDBuildCorridorMap: Failed to create package '%s'."), *MapPackageName);
			return 1;
		}

		TargetWorld = UWorld::CreateWorld(
			EWorldType::Editor,
			/*bInformEngineOfWorld=*/false,
			FName(TEXT("L_Corridor_Greybox")),
			MapPackage,
			/*bAddToRoot=*/true,
			ERHIFeatureLevel::SM6
		);
		bCreatedFreshWorld = true;
	}

	if (TargetWorld == nullptr || MapPackage == nullptr)
	{
		UE_LOG(LogDonbassDrift, Error, TEXT("DDBuildCorridorMap: Failed to obtain UWorld."));
		return 1;
	}

	TargetWorld->SetFlags(RF_Public | RF_Standalone);

	// C++20 ADDGameMode (ADDCharacter + ADDPlayerController) als Standard fuer L_Corridor_Greybox setzen (M1-03)
	if (AWorldSettings* WorldSettings = TargetWorld->GetWorldSettings())
	{
		WorldSettings->DefaultGameMode = ADDGameMode::StaticClass();
	}

	ADDCorridorGreyboxBuilder* Builder = nullptr;
	for (TActorIterator<ADDCorridorGreyboxBuilder> It(TargetWorld); It; ++It)
	{
		Builder = *It;
		break;
	}

	if (Builder == nullptr)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		Builder = TargetWorld->SpawnActor<ADDCorridorGreyboxBuilder>(
			FVector::ZeroVector,
			FRotator::ZeroRotator,
			SpawnParams
		);
	}

	if (Builder == nullptr)
	{
		UE_LOG(LogDonbassDrift, Error, TEXT("DDBuildCorridorMap: Failed to acquire ADDCorridorGreyboxBuilder."));
		TargetWorld->RemoveFromRoot();
		if (bCreatedFreshWorld)
		{
			TargetWorld->DestroyWorld(false);
		}
		else
		{
			TargetWorld->CleanupWorld();
		}
		return 1;
	}

	Builder->SetActorLabel(TEXT("CorridorGreyboxBuilder_M1_02"), false);
	Builder->SetFolderPath(FName(TEXT("04_Zones_And_Spawns")));
	Builder->RebuildCorridorBlockout();

	MapPackage->MarkPackageDirty();

	FSavePackageArgs SaveArgs;
	SaveArgs.TopLevelFlags = RF_Public | RF_Standalone;
	SaveArgs.SaveFlags = SAVE_NoError;
	SaveArgs.bSlowTask = false;
	SaveArgs.Error = GError;

	const bool bSaved = UPackage::SavePackage(MapPackage, TargetWorld, *MapFilePath, SaveArgs);

	TargetWorld->RemoveFromRoot();
	if (bCreatedFreshWorld)
	{
		TargetWorld->DestroyWorld(false);
	}
	else
	{
		TargetWorld->CleanupWorld();
	}

	if (!bSaved || !FPaths::FileExists(MapFilePath))
	{
		UE_LOG(LogDonbassDrift, Error, TEXT("DDBuildCorridorMap: Failed to save map to '%s'."), *MapFilePath);
		return 1;
	}

	UE_LOG(LogDonbassDrift, Display, TEXT("DDBuildCorridorMap: Successfully saved '%s'."), *MapFilePath);
	return 0;
#else
	return 1;
#endif
}
