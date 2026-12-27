// Copyright Donbass Drift Team. All Rights Reserved.

#include "Systems/DDBuildCorridorMapCommandlet.h"
#include "Donbas_Drift.h"

#if WITH_EDITOR
#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/WorldSettings.h"
#include "HAL/FileManager.h"
#include "Misc/PackageName.h"
#include "Misc/Paths.h"
#include "Systems/DDCorridorGreyboxBuilder.h"
#include "UObject/Package.h"
#include "UObject/SavePackage.h"
#endif

UDDBuildCorridorMapCommandlet::UDDBuildCorridorMapCommandlet()
{
	IsClient = false;
	IsEditor = true;
	IsServer = false;
	LogToConsole = true;
	HelpDescription = TEXT("Generates and saves /Game/Maps/L_Corridor_Greybox.umap (M1-02 1x1-km 3-sector greybox).");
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

	UPackage* MapPackage = CreatePackage(*MapPackageName);
	if (MapPackage == nullptr)
	{
		UE_LOG(LogDonbassDrift, Error, TEXT("DDBuildCorridorMap: Failed to create package '%s'."), *MapPackageName);
		return 1;
	}
	MapPackage->FullyLoad();

	UWorld* NewWorld = UWorld::CreateWorld(
		EWorldType::Editor,
		/*bInformEngineOfWorld=*/false,
		FName(TEXT("L_Corridor_Greybox")),
		MapPackage,
		/*bAddToRoot=*/true,
		ERHIFeatureLevel::SM6
	);
	if (NewWorld == nullptr)
	{
		UE_LOG(LogDonbassDrift, Error, TEXT("DDBuildCorridorMap: Failed to create UWorld."));
		return 1;
	}

	NewWorld->SetFlags(RF_Public | RF_Standalone);

	// Vorlaeufigen Third-Person-GameMode (UE5 Mannequin) zuweisen, bis M1-03 ADDCharacter liefert
	if (AWorldSettings* WorldSettings = NewWorld->GetWorldSettings())
	{
		if (UClass* TPGameModeClass = LoadClass<AGameModeBase>(
			nullptr,
			TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonGameMode.BP_ThirdPersonGameMode_C")))
		{
			WorldSettings->DefaultGameMode = TPGameModeClass;
		}
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ADDCorridorGreyboxBuilder* Builder = NewWorld->SpawnActor<ADDCorridorGreyboxBuilder>(
		FVector::ZeroVector,
		FRotator::ZeroRotator,
		SpawnParams
	);
	if (Builder == nullptr)
	{
		UE_LOG(LogDonbassDrift, Error, TEXT("DDBuildCorridorMap: Failed to spawn ADDCorridorGreyboxBuilder."));
		NewWorld->RemoveFromRoot();
		NewWorld->DestroyWorld(false);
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

	const bool bSaved = UPackage::SavePackage(MapPackage, NewWorld, *MapFilePath, SaveArgs);

	NewWorld->RemoveFromRoot();
	NewWorld->DestroyWorld(false);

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
