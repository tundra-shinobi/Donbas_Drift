// Copyright Donbass Drift Team. All Rights Reserved.

#include "Vehicles/DDVehicleBase.h"
#include "Camera/CameraComponent.h"
#include "Character/DDCharacter.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Donbas_Drift.h"
#include "Engine/CollisionProfile.h"
#include "Engine/DataTable.h"
#include "Engine/Engine.h"
#include "Engine/EngineTypes.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "HAL/IConsoleManager.h"
#include "InputAction.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Misc/PackageName.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Sound/SoundBase.h"
#include "UI/DDTextBlueprintLibrary.h"
#include "Vehicles/DDChaosWheeledVehicleMovementComponent.h"
#include "Vehicles/DDMudZoneActor.h"
#include "Vehicles/DDVehicleAccessComponent.h"
#include "Vehicles/DDVehicleTrunkComponent.h"
#include "Vehicles/DDVehicleWheel.h"

namespace
{
#if !UE_BUILD_SHIPPING
	ADDVehicleBase* FindActiveOrClosestVehicle(UWorld* World)
	{
		if (World == nullptr)
		{
			return nullptr;
		}

		APlayerController* PC = World->GetFirstPlayerController();
		if (PC != nullptr)
		{
			if (ADDVehicleBase* DrivenVehicle = Cast<ADDVehicleBase>(PC->GetPawn()))
			{
				return DrivenVehicle;
			}
		}

		const FVector RefPos = (PC != nullptr && PC->GetPawn() != nullptr)
			? PC->GetPawn()->GetActorLocation()
			: FVector::ZeroVector;

		ADDVehicleBase* BestVehicle = nullptr;
		float BestDistSq = TNumericLimits<float>::Max();
		for (TActorIterator<ADDVehicleBase> It(World); It; ++It)
		{
			ADDVehicleBase* Candidate = *It;
			if (Candidate != nullptr)
			{
				const float DistSq = FVector::DistSquared(RefPos, Candidate->GetActorLocation());
				if (DistSq < BestDistSq)
				{
					BestDistSq = DistSq;
					BestVehicle = Candidate;
				}
			}
		}
		return BestVehicle;
	}

	FAutoConsoleCommand GCmdVehicleStatus(
		TEXT("dd.VehicleStatus"),
		TEXT("Logs and displays current or nearest ADDVehicleBase telemetry (speed, RPM, gear, engine, fuel, mud, noise/EM signatures, trunk)."),
		FConsoleCommandWithWorldArgsAndOutputDeviceDelegate::CreateStatic(
			[](const TArray<FString>& /*Args*/, UWorld* World, FOutputDevice& Ar)
			{
				ADDVehicleBase* Vehicle = FindActiveOrClosestVehicle(World);
				if (Vehicle == nullptr)
				{
					Ar.Logf(TEXT("dd.VehicleStatus: No ADDVehicleBase found in world."));
					return;
				}

				const UDDChaosWheeledVehicleMovementComponent* MoveComp = Vehicle->GetDDVehicleMovement();
				const UDDVehicleTrunkComponent* TrunkComp = Vehicle->GetVehicleTrunkComponent();
				const float RPM = (MoveComp != nullptr) ? MoveComp->GetEngineRotationSpeed() : 0.0f;
				const int32 Gear = (MoveComp != nullptr) ? MoveComp->GetCurrentGear() : 0;

				const FString StatusMsg = FString::Printf(
					TEXT("[%s] Speed: %.1f km/h | Gear: %d | RPM: %.0f | Engine: %s | Lights: %s | Fuel: %.2f / %.1f L (%.0f%%) | Mud: %s | NoiseSig: %.2f | EMSig: %.2f | Trunk: %d/%d slots (%.1f/%.1f kg)"),
					*Vehicle->GetLocalizedVehicleName().ToString(),
					Vehicle->GetForwardSpeedKmh(),
					Gear,
					RPM,
					Vehicle->IsEngineRunning() ? TEXT("ON") : TEXT("OFF (Stealth)"),
					Vehicle->AreHeadlightsOn() ? TEXT("ON") : TEXT("OFF"),
					Vehicle->GetCurrentFuelLiters(),
					Vehicle->GetFuelCapacityLiters(),
					Vehicle->GetFuelPercent() * 100.0f,
					Vehicle->IsInMud() ? TEXT("YES") : TEXT("NO"),
					Vehicle->GetCurrentNoiseSignature(),
					Vehicle->GetCurrentEMSignature(),
					TrunkComp != nullptr ? TrunkComp->GetUsedSlots() : 0,
					TrunkComp != nullptr ? TrunkComp->GetMaxSlots() : 0,
					TrunkComp != nullptr ? TrunkComp->GetCurrentWeightKg() : 0.0f,
					TrunkComp != nullptr ? TrunkComp->GetMaxWeightKg() : 0.0f
				);

				Ar.Logf(TEXT("%s"), *StatusMsg);
				if (GEngine != nullptr)
				{
					GEngine->AddOnScreenDebugMessage(4104, 6.0f, FColor::Cyan, StatusMsg);
				}
			}
		)
	);

	FAutoConsoleCommand GCmdSetVehicleFuel(
		TEXT("dd.SetVehicleFuel"),
		TEXT("Sets fuel in liters on the driven or closest ADDVehicleBase. Usage: dd.SetVehicleFuel <Liters>"),
		FConsoleCommandWithWorldArgsAndOutputDeviceDelegate::CreateStatic(
			[](const TArray<FString>& Args, UWorld* World, FOutputDevice& Ar)
			{
				if (Args.IsEmpty())
				{
					Ar.Logf(TEXT("Usage: dd.SetVehicleFuel <Liters>"));
					return;
				}

				ADDVehicleBase* Vehicle = FindActiveOrClosestVehicle(World);
				if (Vehicle == nullptr)
				{
					Ar.Logf(TEXT("dd.SetVehicleFuel: No ADDVehicleBase found."));
					return;
				}

				const float TargetFuel = FCString::Atof(*Args[0]);
				Vehicle->SetCurrentFuelLiters(TargetFuel);
				const FString Msg = FString::Printf(
					TEXT("[%s] Fuel set to %.2f / %.1f L (Engine: %s)"),
					*Vehicle->GetLocalizedVehicleName().ToString(),
					Vehicle->GetCurrentFuelLiters(),
					Vehicle->GetFuelCapacityLiters(),
					Vehicle->IsEngineRunning() ? TEXT("ON") : TEXT("OFF")
				);
				Ar.Logf(TEXT("%s"), *Msg);
				if (GEngine != nullptr)
				{
					GEngine->AddOnScreenDebugMessage(4105, 5.0f, FColor::Yellow, Msg);
				}
			}
		)
	);

	FAutoConsoleCommand GCmdRefuelVehicle(
		TEXT("dd.RefuelVehicle"),
		TEXT("Refuels the driven or closest ADDVehicleBase to 100%% tank capacity."),
		FConsoleCommandWithWorldArgsAndOutputDeviceDelegate::CreateStatic(
			[](const TArray<FString>& /*Args*/, UWorld* World, FOutputDevice& Ar)
			{
				ADDVehicleBase* Vehicle = FindActiveOrClosestVehicle(World);
				if (Vehicle == nullptr)
				{
					Ar.Logf(TEXT("dd.RefuelVehicle: No ADDVehicleBase found."));
					return;
				}

				Vehicle->RefuelToFull();
				const FString Msg = FString::Printf(
					TEXT("[%s] Refueled to %.1f L."),
					*Vehicle->GetLocalizedVehicleName().ToString(),
					Vehicle->GetCurrentFuelLiters()
				);
				Ar.Logf(TEXT("%s"), *Msg);
				if (GEngine != nullptr)
				{
					GEngine->AddOnScreenDebugMessage(4106, 5.0f, FColor::Green, Msg);
				}
			}
		)
	);

	FAutoConsoleCommand GCmdTrunkAddTestItem(
		TEXT("dd.TrunkAddTestItem"),
		TEXT("Adds a test item stack to the driven/closest vehicle trunk. Usage: dd.TrunkAddTestItem <ItemId> <Quantity> <UnitWeightKg>"),
		FConsoleCommandWithWorldArgsAndOutputDeviceDelegate::CreateStatic(
			[](const TArray<FString>& Args, UWorld* World, FOutputDevice& Ar)
			{
				if (Args.Num() < 3)
				{
					Ar.Logf(TEXT("Usage: dd.TrunkAddTestItem <ItemId> <Quantity> <UnitWeightKg>"));
					return;
				}

				ADDVehicleBase* Vehicle = FindActiveOrClosestVehicle(World);
				if (Vehicle == nullptr || Vehicle->GetVehicleTrunkComponent() == nullptr)
				{
					Ar.Logf(TEXT("dd.TrunkAddTestItem: No vehicle/trunk found."));
					return;
				}

				UDDVehicleTrunkComponent* Trunk = Vehicle->GetVehicleTrunkComponent();
				const FName ItemId(*Args[0]);
				const int32 Qty = FCString::Atoi(*Args[1]);
				const float UnitKg = FCString::Atof(*Args[2]);
				const bool bAdded = Trunk->TryAddItem(ItemId, Qty, UnitKg);

				const FString Msg = FString::Printf(
					TEXT("[%s Trunk] Add %dx %s (%.1f kg each) -> %s | Used: %d/%d slots, %.1f/%.1f kg"),
					*Vehicle->GetLocalizedVehicleName().ToString(),
					Qty,
					*ItemId.ToString(),
					UnitKg,
					bAdded ? TEXT("SUCCESS") : TEXT("REJECTED (Over Capacity)"),
					Trunk->GetUsedSlots(),
					Trunk->GetMaxSlots(),
					Trunk->GetCurrentWeightKg(),
					Trunk->GetMaxWeightKg()
				);
				Ar.Logf(TEXT("%s"), *Msg);
				if (GEngine != nullptr)
				{
					GEngine->AddOnScreenDebugMessage(4107, 6.0f, bAdded ? FColor::Green : FColor::Orange, Msg);
				}
			}
		)
	);

	FAutoConsoleCommand GCmdTrunkDump(
		TEXT("dd.TrunkDump"),
		TEXT("Dumps all items currently stored in the driven or closest vehicle trunk."),
		FConsoleCommandWithWorldArgsAndOutputDeviceDelegate::CreateStatic(
			[](const TArray<FString>& /*Args*/, UWorld* World, FOutputDevice& Ar)
			{
				ADDVehicleBase* Vehicle = FindActiveOrClosestVehicle(World);
				if (Vehicle == nullptr || Vehicle->GetVehicleTrunkComponent() == nullptr)
				{
					Ar.Logf(TEXT("dd.TrunkDump: No vehicle/trunk found."));
					return;
				}

				const UDDVehicleTrunkComponent* Trunk = Vehicle->GetVehicleTrunkComponent();
				Ar.Logf(
					TEXT("=== [%s] Trunk (%d/%d slots, %.1f/%.1f kg) ==="),
					*Vehicle->GetLocalizedVehicleName().ToString(),
					Trunk->GetUsedSlots(),
					Trunk->GetMaxSlots(),
					Trunk->GetCurrentWeightKg(),
					Trunk->GetMaxWeightKg()
				);
				for (const FDDTrunkItemEntry& Item : Trunk->GetItems())
				{
					Ar.Logf(
						TEXT(" - %s: %d pcs (%.1f kg each, %.1f kg total)"),
						*Item.ItemId.ToString(),
						Item.Quantity,
						Item.UnitWeightKg,
						Item.GetStackWeightKg()
					);
				}
			}
		)
	);
#endif
}

ADDVehicleBase::ADDVehicleBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UDDChaosWheeledVehicleMovementComponent>(AWheeledVehiclePawn::VehicleMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// 1:1 Physik-Chassis-Box als Standard-Root fuer die Greybox-Phase (Upgrade-Pfad B -> A)
	ChassisCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("ChassisCollisionBox"));
	ChassisCollisionBox->SetCollisionProfileName(UCollisionProfile::Vehicle_ProfileName);
	ChassisCollisionBox->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	ChassisCollisionBox->SetSimulatePhysics(true);
	ChassisCollisionBox->SetNotifyRigidBodyCollision(true);
	ChassisCollisionBox->BodyInstance.bUseCCD = true;
	ChassisCollisionBox->SetGenerateOverlapEvents(true);
	ChassisCollisionBox->SetCanEverAffectNavigation(true);
	ChassisCollisionBox->SetBoxExtent(FVector(222.0f, 97.0f, 87.0f));
	SetRootComponent(ChassisCollisionBox);

	// Geerbtes USkeletalMeshComponent an ChassisCollisionBox haengen (bereit fuer M3-01 / Upgrade B->A)
	if (USkeletalMeshComponent* SkelMesh = GetMesh())
	{
		SkelMesh->SetupAttachment(ChassisCollisionBox);
		SkelMesh->SetSimulatePhysics(false);
		SkelMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	if (UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		MoveComp->SetUpdatedComponent(ChassisCollisionBox);
	}

	VisualBodyRoot = CreateDefaultSubobject<USceneComponent>(TEXT("VisualBodyRoot"));
	VisualBodyRoot->SetupAttachment(ChassisCollisionBox);

	VehicleCameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("VehicleCameraBoom"));
	VehicleCameraBoom->SetupAttachment(ChassisCollisionBox);
	VehicleCameraBoom->TargetArmLength = 540.0f;
	VehicleCameraBoom->SocketOffset = FVector(0.0f, 0.0f, 95.0f);
	VehicleCameraBoom->bUsePawnControlRotation = true;
	VehicleCameraBoom->bInheritPitch = true;
	VehicleCameraBoom->bInheritYaw = true;
	VehicleCameraBoom->bInheritRoll = false;
	VehicleCameraBoom->bDoCollisionTest = true;
	VehicleCameraBoom->bEnableCameraLag = true;
	VehicleCameraBoom->CameraLagSpeed = 10.0f;
	VehicleCameraBoom->bEnableCameraRotationLag = true;
	VehicleCameraBoom->CameraRotationLagSpeed = 12.0f;

	VehicleFollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("VehicleFollowCamera"));
	VehicleFollowCamera->SetupAttachment(VehicleCameraBoom, USpringArmComponent::SocketName);
	VehicleFollowCamera->bUsePawnControlRotation = false;

	HeadlightLeft = CreateDefaultSubobject<USpotLightComponent>(TEXT("HeadlightLeft"));
	HeadlightLeft->SetupAttachment(ChassisCollisionBox);
	HeadlightLeft->SetMobility(EComponentMobility::Movable);
	HeadlightLeft->SetIntensityUnits(ELightUnits::Lumens);
	HeadlightLeft->SetInverseExposureBlend(0.35f);
	HeadlightLeft->SetLightColor(FLinearColor(1.0f, 0.91f, 0.72f));
	HeadlightLeft->SetIntensity(65000.0f);
	HeadlightLeft->SetAttenuationRadius(4500.0f);
	HeadlightLeft->SetInnerConeAngle(19.0f);
	HeadlightLeft->SetOuterConeAngle(36.0f);
	HeadlightLeft->SetRelativeRotation(FRotator(-9.0f, 0.0f, 0.0f));
	HeadlightLeft->SetVisibility(false);

	HeadlightRight = CreateDefaultSubobject<USpotLightComponent>(TEXT("HeadlightRight"));
	HeadlightRight->SetupAttachment(ChassisCollisionBox);
	HeadlightRight->SetMobility(EComponentMobility::Movable);
	HeadlightRight->SetIntensityUnits(ELightUnits::Lumens);
	HeadlightRight->SetInverseExposureBlend(0.35f);
	HeadlightRight->SetLightColor(FLinearColor(1.0f, 0.91f, 0.72f));
	HeadlightRight->SetIntensity(65000.0f);
	HeadlightRight->SetAttenuationRadius(4500.0f);
	HeadlightRight->SetInnerConeAngle(19.0f);
	HeadlightRight->SetOuterConeAngle(36.0f);
	HeadlightRight->SetRelativeRotation(FRotator(-9.0f, 0.0f, 0.0f));
	HeadlightRight->SetVisibility(false);

	TaillightLeft = CreateDefaultSubobject<UPointLightComponent>(TEXT("TaillightLeft"));
	TaillightLeft->SetupAttachment(ChassisCollisionBox);
	TaillightLeft->SetMobility(EComponentMobility::Movable);
	TaillightLeft->SetIntensityUnits(ELightUnits::Lumens);
	TaillightLeft->SetInverseExposureBlend(0.45f);
	TaillightLeft->SetLightColor(FLinearColor(1.0f, 0.08f, 0.03f));
	TaillightLeft->SetIntensity(1800.0f);
	TaillightLeft->SetAttenuationRadius(260.0f);
	TaillightLeft->SetCastShadows(false);
	TaillightLeft->SetVisibility(false);

	TaillightRight = CreateDefaultSubobject<UPointLightComponent>(TEXT("TaillightRight"));
	TaillightRight->SetupAttachment(ChassisCollisionBox);
	TaillightRight->SetMobility(EComponentMobility::Movable);
	TaillightRight->SetIntensityUnits(ELightUnits::Lumens);
	TaillightRight->SetInverseExposureBlend(0.45f);
	TaillightRight->SetLightColor(FLinearColor(1.0f, 0.08f, 0.03f));
	TaillightRight->SetIntensity(1800.0f);
	TaillightRight->SetAttenuationRadius(260.0f);
	TaillightRight->SetCastShadows(false);
	TaillightRight->SetVisibility(false);

	EngineAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("EngineAudioComponent"));
	EngineAudioComponent->SetupAttachment(ChassisCollisionBox);
	EngineAudioComponent->bAutoActivate = false;

	VehicleAccessComponent = CreateDefaultSubobject<UDDVehicleAccessComponent>(TEXT("VehicleAccessComponent"));
	VehicleTrunkComponent = CreateDefaultSubobject<UDDVehicleTrunkComponent>(TEXT("VehicleTrunkComponent"));
}

void ADDVehicleBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	LoadAndApplyVehicleConfig();
	ClearGreyboxBodyVisuals();
	BuildGreyboxBodyVisuals();
	RebuildLightVisualComponents();
	RebuildWheelVisualComponents();
	RefreshLightVisualState();
}

void ADDVehicleBase::BeginPlay()
{
	LoadAndApplyVehicleConfig();

	if (GeneratedGreyboxParts.IsEmpty())
	{
		BuildGreyboxBodyVisuals();
	}
	if (HeadlampLensMeshes.IsEmpty() || TaillightLensMeshes.IsEmpty())
	{
		RebuildLightVisualComponents();
	}
	if (WheelVisualMeshes.Num() != WheelDefinitions.Num())
	{
		RebuildWheelVisualComponents();
	}

	CurrentFuelLiters = FMath::Clamp(ActiveConfig.InitialFuelLiters, 0.0f, ActiveConfig.FuelCapacityLiters);
	SetHeadlightsEnabled(bHeadlightsOn);

	Super::BeginPlay();

	SetEngineRunning(bEngineRunning);
	UpdateStealthSignatures();
}

void ADDVehicleBase::Tick(const float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UpdateFuelAndEngine(DeltaSeconds);
	UpdateMudInteraction(DeltaSeconds);
	UpdateVisualWheels();
	UpdateEngineAudio();
	UpdateStealthSignatures();
}

void ADDVehicleBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	EnsureInputActionsLoaded();

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInput == nullptr)
	{
		return;
	}

	if (ThrottleAction != nullptr)
	{
		EnhancedInput->BindAction(ThrottleAction, ETriggerEvent::Triggered, this, &ADDVehicleBase::HandleThrottleInput);
		EnhancedInput->BindAction(ThrottleAction, ETriggerEvent::Completed, this, &ADDVehicleBase::HandleThrottleReleased);
	}

	if (BrakeAction != nullptr)
	{
		EnhancedInput->BindAction(BrakeAction, ETriggerEvent::Triggered, this, &ADDVehicleBase::HandleBrakeInput);
		EnhancedInput->BindAction(BrakeAction, ETriggerEvent::Completed, this, &ADDVehicleBase::HandleBrakeReleased);
	}

	if (SteerAction != nullptr)
	{
		EnhancedInput->BindAction(SteerAction, ETriggerEvent::Triggered, this, &ADDVehicleBase::HandleSteerInput);
		EnhancedInput->BindAction(SteerAction, ETriggerEvent::Completed, this, &ADDVehicleBase::HandleSteerReleased);
	}

	if (HandbrakeAction != nullptr)
	{
		EnhancedInput->BindAction(HandbrakeAction, ETriggerEvent::Started, this, &ADDVehicleBase::HandleHandbrakePressed);
		EnhancedInput->BindAction(HandbrakeAction, ETriggerEvent::Completed, this, &ADDVehicleBase::HandleHandbrakeReleased);
	}

	if (EngineToggleAction != nullptr)
	{
		EnhancedInput->BindAction(EngineToggleAction, ETriggerEvent::Started, this, &ADDVehicleBase::HandleEngineToggleInput);
	}

	if (HeadlightsAction != nullptr)
	{
		EnhancedInput->BindAction(HeadlightsAction, ETriggerEvent::Started, this, &ADDVehicleBase::HandleHeadlightsInput);
	}

	if (ExitVehicleAction != nullptr)
	{
		EnhancedInput->BindAction(ExitVehicleAction, ETriggerEvent::Started, this, &ADDVehicleBase::HandleExitVehicleInput);
	}

	if (LookAction != nullptr)
	{
		EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &ADDVehicleBase::HandleLookInput);
	}

	if (MouseLookAction != nullptr && MouseLookAction != LookAction)
	{
		EnhancedInput->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ADDVehicleBase::HandleLookInput);
	}
}

void ADDVehicleBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		MoveComp->SetHandbrakeInput(false);
		MoveComp->WakeVehicleRigidBody();
	}

	if (bAutoStartEngineOnPlayerPossess && !bEngineRunning && CurrentFuelLiters > KINDA_SMALL_NUMBER)
	{
		SetEngineRunning(true);
	}
}

void ADDVehicleBase::UnPossessed()
{
	RequestedThrottleInput = 0.0f;
	RequestedBrakeInput = 0.0f;

	if (UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		MoveComp->SetThrottleInput(0.0f);
		MoveComp->SetBrakeInput(0.0f);
		MoveComp->SetSteeringInput(0.0f);
		if (FMath::Abs(GetForwardSpeedKmh()) < 5.0f)
		{
			MoveComp->SetHandbrakeInput(true);
		}
	}

	Super::UnPossessed();
}

bool ADDVehicleBase::CanInteract_Implementation(const ADDCharacter* InteractingCharacter) const
{
	if (InteractingCharacter == nullptr || VehicleAccessComponent == nullptr)
	{
		return false;
	}
	return VehicleAccessComponent->FindClosestAvailableDoorIndex(InteractingCharacter->GetActorLocation()) != INDEX_NONE;
}

FText ADDVehicleBase::GetInteractionPromptText_Implementation(const ADDCharacter* /*InteractingCharacter*/) const
{
	return UDDTextBlueprintLibrary::GetUIText(FName(TEXT("UI_PROMPT_ENTER_VEHICLE")));
}

bool ADDVehicleBase::Interact_Implementation(ADDCharacter* InteractingCharacter)
{
	return VehicleAccessComponent != nullptr && VehicleAccessComponent->TryEnterVehicle(InteractingCharacter);
}

void ADDVehicleBase::ToggleEngine()
{
	SetEngineRunning(!bEngineRunning);
}

bool ADDVehicleBase::SetEngineRunning(const bool bShouldRun)
{
	const bool bCanRun = bShouldRun && (CurrentFuelLiters > KINDA_SMALL_NUMBER);
	const bool bStateChanged = (bEngineRunning != bCanRun);
	bEngineRunning = bCanRun;

	if (UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		if (bEngineRunning)
		{
			MoveComp->bReverseAsBrake = true;
			MoveComp->WakeVehicleRigidBody();
			if (MoveComp->GetCurrentGear() == 0 && FMath::Abs(GetForwardSpeedKmh()) < 1.0f)
			{
				MoveComp->SetTargetGear(1, true);
			}
			MoveComp->SetThrottleInput(RequestedThrottleInput);
			MoveComp->SetBrakeInput(RequestedBrakeInput);
		}
		else
		{
			// Verhindert automatischen Rueckwaertsgang bei abgestelltem Motor: Freilauf in Neutral + reine Radbremse
			MoveComp->SetThrottleInput(0.0f);
			MoveComp->bReverseAsBrake = false;
			MoveComp->SetTargetGear(0, true);
			MoveComp->SetBrakeInput(RequestedBrakeInput);
		}
	}

	UpdateEngineAudio();
	UpdateStealthSignatures();

	if (bStateChanged)
	{
		OnVehicleEngineStateChanged.Broadcast(bEngineRunning);
	}

	return bEngineRunning;
}

void ADDVehicleBase::ToggleHeadlights()
{
	SetHeadlightsEnabled(!bHeadlightsOn);
}

void ADDVehicleBase::SetHeadlightsEnabled(const bool bEnabled)
{
	bHeadlightsOn = bEnabled;

	if (HeadlightLeft != nullptr)
	{
		HeadlightLeft->SetVisibility(bHeadlightsOn);
	}
	if (HeadlightRight != nullptr)
	{
		HeadlightRight->SetVisibility(bHeadlightsOn);
	}
	if (TaillightLeft != nullptr)
	{
		TaillightLeft->SetVisibility(bHeadlightsOn);
	}
	if (TaillightRight != nullptr)
	{
		TaillightRight->SetVisibility(bHeadlightsOn);
	}

	RefreshLightVisualState();
	UpdateStealthSignatures();
}

void ADDVehicleBase::SetCurrentFuelLiters(const float NewFuelLiters)
{
	CurrentFuelLiters = FMath::Clamp(NewFuelLiters, 0.0f, ActiveConfig.FuelCapacityLiters);
	if (CurrentFuelLiters <= KINDA_SMALL_NUMBER && bEngineRunning)
	{
		SetEngineRunning(false);
	}
}

void ADDVehicleBase::RefuelToFull()
{
	SetCurrentFuelLiters(ActiveConfig.FuelCapacityLiters);
}

float ADDVehicleBase::GetFuelPercent() const
{
	return (ActiveConfig.FuelCapacityLiters > KINDA_SMALL_NUMBER)
		? (CurrentFuelLiters / ActiveConfig.FuelCapacityLiters)
		: 0.0f;
}

float ADDVehicleBase::GetForwardSpeedKmh() const
{
	if (const UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		return MoveComp->GetForwardSpeed() * 0.036f;
	}
	return 0.0f;
}

FText ADDVehicleBase::GetLocalizedVehicleName() const
{
	return UDDTextBlueprintLibrary::GetUIText(ActiveConfig.DisplayNameStringKey);
}

UDDChaosWheeledVehicleMovementComponent* ADDVehicleBase::GetDDVehicleMovement() const
{
	return Cast<UDDChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent());
}

float ADDVehicleBase::GetSpawnRootHeightAboveGroundCm() const
{
	const float SafeClearance = FMath::Max(10.0f, ActiveConfig.GroundClearanceCm);
	const float BodyBoxHeight = FMath::Max(40.0f, ActiveConfig.ChassisHeightCm - SafeClearance);
	return SafeClearance + 0.5f * BodyBoxHeight;
}

void ADDVehicleBase::ClearGreyboxBodyVisuals()
{
	for (UStaticMeshComponent* OldPart : GeneratedGreyboxParts)
	{
		if (OldPart != nullptr)
		{
			OldPart->DestroyComponent();
		}
	}
	GeneratedGreyboxParts.Empty();
}

void ADDVehicleBase::BuildGreyboxBodyVisuals()
{
}

UStaticMeshComponent* ADDVehicleBase::AddGreyboxBodyPart(
	const FName ComponentName,
	const FVector& LocalCenterAboveGroundCm,
	const FVector& SizeCm,
	UMaterialInterface* Material,
	const FRotator& LocalRotation)
{
	if (VisualBodyRoot == nullptr)
	{
		return nullptr;
	}

	UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/LevelPrototyping/Meshes/SM_Cube.SM_Cube"));
	if (CubeMesh == nullptr)
	{
		CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	}
	if (CubeMesh == nullptr)
	{
		return nullptr;
	}

	UStaticMeshComponent* PartComp = NewObject<UStaticMeshComponent>(this, ComponentName);
	if (PartComp == nullptr)
	{
		return nullptr;
	}

	PartComp->CreationMethod = EComponentCreationMethod::UserConstructionScript;
	PartComp->SetupAttachment(VisualBodyRoot);
	PartComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PartComp->SetGenerateOverlapEvents(false);
	PartComp->SetCanEverAffectNavigation(false);
	PartComp->SetStaticMesh(CubeMesh);

	const FBox LocalBounds = CubeMesh->GetBoundingBox();
	const FVector SafeLocalSize = LocalBounds.GetSize().ComponentMax(FVector(1.0f, 1.0f, 1.0f));
	const FVector Scale3D(
		SizeCm.X / SafeLocalSize.X,
		SizeCm.Y / SafeLocalSize.Y,
		SizeCm.Z / SafeLocalSize.Z
	);

	// LocalCenterAboveGroundCm hat Z relativ zur Strassenebene (0 = Boden unter den Reifen),
	// waehrend ChassisCollisionBox sein Zentrum auf GetSpawnRootHeightAboveGroundCm() hat.
	const FVector ChassisRelativeCenter(
		LocalCenterAboveGroundCm.X,
		LocalCenterAboveGroundCm.Y,
		LocalCenterAboveGroundCm.Z - GetSpawnRootHeightAboveGroundCm()
	);
	const FQuat RotQuat = LocalRotation.Quaternion();
	const FVector AdjustedLocation = ChassisRelativeCenter - RotQuat.RotateVector(LocalBounds.GetCenter() * Scale3D);

	PartComp->SetRelativeLocationAndRotation(AdjustedLocation, LocalRotation);
	PartComp->SetRelativeScale3D(Scale3D);

	if (Material != nullptr)
	{
		const int32 NumMats = FMath::Max(1, PartComp->GetNumMaterials());
		for (int32 MatIdx = 0; MatIdx < NumMats; ++MatIdx)
		{
			PartComp->SetMaterial(MatIdx, Material);
		}
	}

	if (GetWorld() != nullptr && !PartComp->IsRegistered())
	{
		PartComp->RegisterComponent();
	}

	GeneratedGreyboxParts.Add(PartComp);
	return PartComp;
}

void ADDVehicleBase::LoadAndApplyVehicleConfig()
{
	if (VehicleConfigTable == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Data/Balancing/DT_VehicleConfig")))
	{
		VehicleConfigTable = LoadObject<UDataTable>(nullptr, TEXT("/Game/Data/Balancing/DT_VehicleConfig.DT_VehicleConfig"));
	}

	if (VehicleConfigTable != nullptr && !VehicleConfigRowName.IsNone())
	{
		if (const FDDVehicleConfigRow* FoundRow = VehicleConfigTable->FindRow<FDDVehicleConfigRow>(
			VehicleConfigRowName,
			TEXT("ADDVehicleBase::LoadAndApplyVehicleConfig"),
			false))
		{
			ActiveConfig = *FoundRow;
		}
	}

	// 1. 1:1 Chassis-Kollisionsbox & Bodenfreiheit konfigurieren
	const float SafeClearance = FMath::Max(10.0f, ActiveConfig.GroundClearanceCm);
	const float BodyBoxHeight = FMath::Max(40.0f, ActiveConfig.ChassisHeightCm - SafeClearance);
	const float RootHeightAboveGround = SafeClearance + 0.5f * BodyBoxHeight;

	if (ChassisCollisionBox != nullptr)
	{
		ChassisCollisionBox->SetBoxExtent(FVector(
			0.5f * ActiveConfig.ChassisLengthCm,
			0.5f * ActiveConfig.ChassisWidthCm,
			0.5f * BodyBoxHeight
		));
	}

	// 2. Kamera-Parameter aus DataTable
	if (VehicleCameraBoom != nullptr)
	{
		VehicleCameraBoom->TargetArmLength = ActiveConfig.CameraArmLengthCm;
		VehicleCameraBoom->SocketOffset = FVector(0.0f, 0.0f, ActiveConfig.CameraSocketOffsetZCm);
		VehicleCameraBoom->CameraLagSpeed = ActiveConfig.CameraLagSpeed;
	}

	// 3. Scheinwerfer- & Ruecklicht-Parameter aus DataTable
	for (USpotLightComponent* LightComp : { HeadlightLeft.Get(), HeadlightRight.Get() })
	{
		if (LightComp != nullptr)
		{
			LightComp->SetIntensityUnits(ELightUnits::Lumens);
			LightComp->SetInverseExposureBlend(0.35f);
			LightComp->SetIntensity(ActiveConfig.HeadlightIntensityLumens);
			LightComp->SetAttenuationRadius(ActiveConfig.HeadlightAttenuationRadiusCm);
			LightComp->SetOuterConeAngle(ActiveConfig.HeadlightOuterConeAngleDeg);
			LightComp->SetInnerConeAngle(ActiveConfig.HeadlightOuterConeAngleDeg * 0.55f);
		}
	}
	if (HeadlightLeft != nullptr)
	{
		HeadlightLeft->SetRelativeLocation(HeadlightLocalOffsetLeftCm);
	}
	if (HeadlightRight != nullptr)
	{
		HeadlightRight->SetRelativeLocation(HeadlightLocalOffsetRightCm);
	}
	if (TaillightLeft != nullptr)
	{
		TaillightLeft->SetRelativeLocation(TaillightLocalOffsetLeftCm);
	}
	if (TaillightRight != nullptr)
	{
		TaillightRight->SetRelativeLocation(TaillightLocalOffsetRightCm);
	}

	// 4. Kofferraum-Kapazitaet aus DataTable
	if (VehicleTrunkComponent != nullptr)
	{
		VehicleTrunkComponent->ConfigureCapacity(ActiveConfig.MaxTrunkSlots, ActiveConfig.MaxTrunkWeightKg);
	}

	// 5. Chaos-Vehicle-Movement-Setup aus DataTable
	UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement();
	if (MoveComp == nullptr)
	{
		return;
	}

	// Automatisches Umschalten auf USkeletalMesh, sobald in M3-01 / Variante A ein geriggtes Asset zugewiesen wird
	USkeletalMeshComponent* SkelComp = GetMesh();
	const bool bUseRiggedSkeletalMesh = SkelComp != nullptr
		&& SkelComp->GetSkeletalMeshAsset() != nullptr
		&& SkelComp->GetPhysicsAsset() != nullptr;

	if (bUseRiggedSkeletalMesh)
	{
		if (ChassisCollisionBox != nullptr)
		{
			ChassisCollisionBox->SetSimulatePhysics(false);
			ChassisCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}
		SkelComp->SetCollisionProfileName(UCollisionProfile::Vehicle_ProfileName);
		SkelComp->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
		SkelComp->SetSimulatePhysics(true);
		MoveComp->SetUpdatedComponent(SkelComp);
	}
	else if (ChassisCollisionBox != nullptr)
	{
		MoveComp->SetUpdatedComponent(ChassisCollisionBox);
	}

	MoveComp->Mass = ActiveConfig.ChassisMassKg;
	MoveComp->ChassisWidth = ActiveConfig.ChassisWidthCm;
	MoveComp->ChassisHeight = ActiveConfig.ChassisHeightCm;
	MoveComp->DragCoefficient = ActiveConfig.DragCoefficient;
	MoveComp->DownforceCoefficient = 0.15f;
	MoveComp->bEnableCenterOfMassOverride = true;
	MoveComp->CenterOfMassOverride = FVector(ActiveConfig.CenterOfMassOffsetXCm, 0.0f, ActiveConfig.CenterOfMassOffsetZCm);
	MoveComp->InertiaTensorScale = FVector(1.15f, 1.15f, 1.25f);

	MoveComp->bMechanicalSimEnabled = true;
	MoveComp->bSuspensionEnabled = true;
	MoveComp->bWheelFrictionEnabled = true;

	// Motor-Drehmomentkurve (zwingend erforderlich fuer Chaos Vehicles MechanicalSim!)
	MoveComp->EngineSetup.MaxTorque = ActiveConfig.MaxEngineTorqueNm;
	MoveComp->EngineSetup.MaxRPM = ActiveConfig.MaxEngineRPM;
	MoveComp->EngineSetup.EngineIdleRPM = ActiveConfig.EngineIdleRPM;
	MoveComp->EngineSetup.EngineBrakeEffect = ActiveConfig.EngineBrakeEffect;
	MoveComp->EngineSetup.EngineRevUpMOI = ActiveConfig.EngineRevUpMOI;
	MoveComp->EngineSetup.EngineRevDownRate = ActiveConfig.EngineRevDownRate;

	FRichCurve* TorqueRichCurve = MoveComp->EngineSetup.TorqueCurve.GetRichCurve();
	TorqueRichCurve->Reset();
	if (UsesHeavyDieselTorqueCurve())
	{
		// Breitbandiges Diesel-Plateau ab niedriger Drehzahl (KamAZ-6x6 / Ural-4320)
		TorqueRichCurve->AddKey(0.0f, 0.62f);
		TorqueRichCurve->AddKey(ActiveConfig.EngineIdleRPM, 0.84f);
		TorqueRichCurve->AddKey(ActiveConfig.MaxEngineRPM * 0.48f, 1.00f);
		TorqueRichCurve->AddKey(ActiveConfig.MaxEngineRPM * 0.78f, 0.94f);
		TorqueRichCurve->AddKey(ActiveConfig.MaxEngineRPM, 0.68f);
	}
	else
	{
		// Agiler Vierzylinder-Benziner (UAZ-452 Buchanka)
		TorqueRichCurve->AddKey(0.0f, 0.48f);
		TorqueRichCurve->AddKey(ActiveConfig.EngineIdleRPM, 0.68f);
		TorqueRichCurve->AddKey(ActiveConfig.MaxEngineRPM * 0.55f, 1.00f);
		TorqueRichCurve->AddKey(ActiveConfig.MaxEngineRPM * 0.82f, 0.92f);
		TorqueRichCurve->AddKey(ActiveConfig.MaxEngineRPM, 0.72f);
	}

	// Getriebe & Allrad-Differential
	MoveComp->DifferentialSetup.DifferentialType = EVehicleDifferential::AllWheelDrive;
	MoveComp->DifferentialSetup.FrontRearSplit = ActiveConfig.FrontRearTorqueSplit;

	MoveComp->TransmissionSetup.bUseAutomaticGears = true;
	MoveComp->TransmissionSetup.bUseAutoReverse = true;
	MoveComp->TransmissionSetup.FinalRatio = ActiveConfig.FinalDriveRatio;
	MoveComp->TransmissionSetup.ChangeUpRPM = ActiveConfig.ChangeUpRPM;
	MoveComp->TransmissionSetup.ChangeDownRPM = ActiveConfig.ChangeDownRPM;
	MoveComp->TransmissionSetup.GearChangeTime = ActiveConfig.GearChangeTimeSeconds;
	MoveComp->TransmissionSetup.TransmissionEfficiency = 0.90f;
	MoveComp->TransmissionSetup.ForwardGearRatios.Reset();
	MoveComp->TransmissionSetup.ReverseGearRatios.Reset();

	if (UsesHeavyDieselTorqueCurve())
	{
		// 5-Gang LKW-Getriebe (kurzer Kriech-/Anfahrgang fuer 9,2t Masse im Schlamm)
		MoveComp->TransmissionSetup.ForwardGearRatios = { 5.65f, 3.12f, 1.88f, 1.28f, 1.00f };
		MoveComp->TransmissionSetup.ReverseGearRatios = { 5.25f };
	}
	else
	{
		// 4-Gang UAZ-Allradgetriebe
		MoveComp->TransmissionSetup.ForwardGearRatios = { 3.78f, 2.32f, 1.48f, 1.00f };
		MoveComp->TransmissionSetup.ReverseGearRatios = { 3.85f };
	}

	// Lenkkurve & Input-Traegheit (differenziert wendige Buchanka vs. schweren KamAZ)
	MoveComp->SteeringInputRate.RiseRate = ActiveConfig.SteeringInputRiseRate;
	MoveComp->SteeringInputRate.FallRate = ActiveConfig.SteeringInputFallRate;
	MoveComp->ThrottleInputRate.RiseRate = UsesHeavyDieselTorqueCurve() ? 3.2f : 6.0f;
	MoveComp->ThrottleInputRate.FallRate = 8.0f;
	MoveComp->BrakeInputRate.RiseRate = 7.0f;
	MoveComp->BrakeInputRate.FallRate = 10.0f;

	MoveComp->SteeringSetup.SteeringType = ESteeringType::AngleRatio;
	MoveComp->SteeringSetup.AngleRatio = 0.75f;
	FRichCurve* SteerCurve = MoveComp->SteeringSetup.SteeringCurve.GetRichCurve();
	SteerCurve->Reset();
	SteerCurve->AddKey(0.0f, 1.0f);
	SteerCurve->AddKey(20.0f, 0.85f);
	SteerCurve->AddKey(45.0f, 0.55f);
	SteerCurve->AddKey(75.0f, 0.38f);

	// Rad-Setups (4x4 bzw. 6x6) synchronisieren
	const float AutoWheelLocalZ = ActiveConfig.WheelRadiusCm - RootHeightAboveGround;
	MoveComp->WheelSetups.Reset();
	MoveComp->WheelSetups.Reserve(WheelDefinitions.Num());

	for (FDDVehicleWheelDefinition& Def : WheelDefinitions)
	{
		if (Def.WheelClass == nullptr)
		{
			continue;
		}

		if (UDDVehicleWheelBase* WheelCDO = Cast<UDDVehicleWheelBase>(Def.WheelClass->GetDefaultObject()))
		{
			WheelCDO->ApplyConfigFromRow(ActiveConfig, Def.bIsSteeredFront, Def.bHasHandbrake);
		}

		if (Def.bAutoComputeVerticalOffset)
		{
			Def.LocalOffsetCm.Z = AutoWheelLocalZ;
		}

		FChaosWheelSetup ChaosSetup;
		ChaosSetup.WheelClass = Def.WheelClass;
		ChaosSetup.BoneName = Def.BoneName;
		ChaosSetup.AdditionalOffset = Def.LocalOffsetCm;
		MoveComp->WheelSetups.Add(ChaosSetup);
	}

	if (GetWorld() != nullptr && GetWorld()->IsGameWorld())
	{
		MoveComp->RecreatePhysicsState();
	}
}

void ADDVehicleBase::RebuildWheelVisualComponents()
{
	for (UStaticMeshComponent* OldWheelMesh : WheelVisualMeshes)
	{
		if (OldWheelMesh != nullptr)
		{
			OldWheelMesh->DestroyComponent();
		}
	}
	WheelVisualMeshes.Empty();

	for (USceneComponent* OldPivot : WheelHubPivots)
	{
		if (OldPivot != nullptr)
		{
			OldPivot->DestroyComponent();
		}
	}
	WheelHubPivots.Empty();

	if (ChassisCollisionBox == nullptr)
	{
		return;
	}

	UStaticMesh* CylinderMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/LevelPrototyping/Meshes/SM_Cylinder.SM_Cylinder"));
	if (CylinderMesh == nullptr)
	{
		CylinderMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	}
	if (CylinderMesh == nullptr)
	{
		return;
	}

	UMaterialInterface* TireMaterial = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/LevelPrototyping/Materials/MI_PrototypeGrid_TopDark.MI_PrototypeGrid_TopDark")
	);

	const FBox LocalBounds = CylinderMesh->GetBoundingBox();
	const FVector SafeLocalSize = LocalBounds.GetSize().ComponentMax(FVector(1.0f, 1.0f, 1.0f));
	const float WheelDiameterCm = 2.0f * ActiveConfig.WheelRadiusCm;
	const FVector CylinderScale(
		WheelDiameterCm / SafeLocalSize.X,
		WheelDiameterCm / SafeLocalSize.Y,
		ActiveConfig.WheelWidthCm / SafeLocalSize.Z
	);
	const FRotator CylinderRollRot(0.0f, 0.0f, 90.0f);
	const FVector CylinderLocalOffset = -(CylinderRollRot.Quaternion().RotateVector(LocalBounds.GetCenter() * CylinderScale));

	for (int32 Idx = 0; Idx < WheelDefinitions.Num(); ++Idx)
	{
		const FDDVehicleWheelDefinition& Def = WheelDefinitions[Idx];

		const FName PivotName(*FString::Printf(TEXT("WheelHubPivot_%02d"), Idx));
		USceneComponent* HubPivot = NewObject<USceneComponent>(this, PivotName);
		HubPivot->CreationMethod = EComponentCreationMethod::UserConstructionScript;
		HubPivot->SetupAttachment(ChassisCollisionBox);
		HubPivot->SetRelativeLocation(Def.LocalOffsetCm);

		const FName MeshName(*FString::Printf(TEXT("WheelVisualMesh_%02d"), Idx));
		UStaticMeshComponent* WheelMesh = NewObject<UStaticMeshComponent>(this, MeshName);
		WheelMesh->CreationMethod = EComponentCreationMethod::UserConstructionScript;
		WheelMesh->SetupAttachment(HubPivot);
		WheelMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		WheelMesh->SetGenerateOverlapEvents(false);
		WheelMesh->SetCanEverAffectNavigation(false);
		WheelMesh->SetStaticMesh(CylinderMesh);
		WheelMesh->SetRelativeLocationAndRotation(CylinderLocalOffset, CylinderRollRot);
		WheelMesh->SetRelativeScale3D(CylinderScale);

		if (TireMaterial != nullptr)
		{
			const int32 NumMats = FMath::Max(1, WheelMesh->GetNumMaterials());
			for (int32 MatIdx = 0; MatIdx < NumMats; ++MatIdx)
			{
				WheelMesh->SetMaterial(MatIdx, TireMaterial);
			}
		}

		if (GetWorld() != nullptr)
		{
			if (!HubPivot->IsRegistered())
			{
				HubPivot->RegisterComponent();
			}
			if (!WheelMesh->IsRegistered())
			{
				WheelMesh->RegisterComponent();
			}
		}

		WheelHubPivots.Add(HubPivot);
		WheelVisualMeshes.Add(WheelMesh);
	}
}

void ADDVehicleBase::RebuildLightVisualComponents()
{
	for (UStaticMeshComponent* OldLens : HeadlampLensMeshes)
	{
		if (OldLens != nullptr)
		{
			OldLens->DestroyComponent();
		}
	}
	HeadlampLensMeshes.Empty();

	for (UStaticMeshComponent* OldLens : TaillightLensMeshes)
	{
		if (OldLens != nullptr)
		{
			OldLens->DestroyComponent();
		}
	}
	TaillightLensMeshes.Empty();

	if (ChassisCollisionBox == nullptr)
	{
		return;
	}

	UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh == nullptr)
	{
		CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/LevelPrototyping/Meshes/SM_Cube.SM_Cube"));
	}
	if (CubeMesh == nullptr)
	{
		return;
	}

	UMaterialInterface* BaseShapeMat = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")
	);
	if (BaseShapeMat != nullptr)
	{
		HeadlampDynamicMID = UMaterialInstanceDynamic::Create(BaseShapeMat, this);
		TaillightDynamicMID = UMaterialInstanceDynamic::Create(BaseShapeMat, this);
	}

	const FBox LocalBounds = CubeMesh->GetBoundingBox();
	const FVector SafeLocalSize = LocalBounds.GetSize().ComponentMax(FVector(1.0f, 1.0f, 1.0f));

	auto SpawnLensMesh = [&](const FName MeshName, const FVector& ChassisRelLocation, const FVector& SizeCm, UMaterialInterface* Mat) -> UStaticMeshComponent*
	{
		UStaticMeshComponent* LensComp = NewObject<UStaticMeshComponent>(this, MeshName);
		if (LensComp == nullptr)
		{
			return nullptr;
		}

		const FVector Scale3D(
			SizeCm.X / SafeLocalSize.X,
			SizeCm.Y / SafeLocalSize.Y,
			SizeCm.Z / SafeLocalSize.Z
		);
		const FVector AdjustedLoc = ChassisRelLocation - (LocalBounds.GetCenter() * Scale3D);

		LensComp->CreationMethod = EComponentCreationMethod::UserConstructionScript;
		LensComp->SetupAttachment(ChassisCollisionBox);
		LensComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		LensComp->SetGenerateOverlapEvents(false);
		LensComp->SetCanEverAffectNavigation(false);
		LensComp->SetCastShadow(false);
		LensComp->SetStaticMesh(CubeMesh);
		LensComp->SetRelativeLocation(AdjustedLoc);
		LensComp->SetRelativeScale3D(Scale3D);

		if (Mat != nullptr)
		{
			LensComp->SetMaterial(0, Mat);
		}
		if (GetWorld() != nullptr && !LensComp->IsRegistered())
		{
			LensComp->RegisterComponent();
		}
		return LensComp;
	};

	const FVector FrontLeftPos(HeadlampLensLocalXCm, HeadlightLocalOffsetLeftCm.Y, HeadlightLocalOffsetLeftCm.Z);
	const FVector FrontRightPos(HeadlampLensLocalXCm, HeadlightLocalOffsetRightCm.Y, HeadlightLocalOffsetRightCm.Z);
	const FVector RearLeftPos(TaillightLensLocalXCm, TaillightLocalOffsetLeftCm.Y, TaillightLocalOffsetLeftCm.Z);
	const FVector RearRightPos(TaillightLensLocalXCm, TaillightLocalOffsetRightCm.Y, TaillightLocalOffsetRightCm.Z);

	if (UStaticMeshComponent* FL = SpawnLensMesh(TEXT("HeadlampLens_Left"), FrontLeftPos, HeadlampLensSizeCm, HeadlampDynamicMID))
	{
		HeadlampLensMeshes.Add(FL);
	}
	if (UStaticMeshComponent* FR = SpawnLensMesh(TEXT("HeadlampLens_Right"), FrontRightPos, HeadlampLensSizeCm, HeadlampDynamicMID))
	{
		HeadlampLensMeshes.Add(FR);
	}
	if (UStaticMeshComponent* RL = SpawnLensMesh(TEXT("TaillightLens_Left"), RearLeftPos, TaillightLensSizeCm, TaillightDynamicMID))
	{
		TaillightLensMeshes.Add(RL);
	}
	if (UStaticMeshComponent* RR = SpawnLensMesh(TEXT("TaillightLens_Right"), RearRightPos, TaillightLensSizeCm, TaillightDynamicMID))
	{
		TaillightLensMeshes.Add(RR);
	}
}

void ADDVehicleBase::RefreshLightVisualState()
{
	if (HeadlampDynamicMID != nullptr)
	{
		const FLinearColor FrontColor = bHeadlightsOn
			? FLinearColor(6.0f, 5.2f, 3.2f, 1.0f)
			: FLinearColor(0.10f, 0.11f, 0.12f, 1.0f);
		HeadlampDynamicMID->SetVectorParameterValue(TEXT("Color"), FrontColor);
	}
	if (TaillightDynamicMID != nullptr)
	{
		const FLinearColor RearColor = bHeadlightsOn
			? FLinearColor(5.5f, 0.12f, 0.04f, 1.0f)
			: FLinearColor(0.14f, 0.03f, 0.03f, 1.0f);
		TaillightDynamicMID->SetVectorParameterValue(TEXT("Color"), RearColor);
	}
}

void ADDVehicleBase::UpdateVisualWheels()
{
	UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement();
	if (MoveComp == nullptr || !MoveComp->PhysicsVehicleOutput().IsValid())
	{
		return;
	}

	const int32 NumWheels = FMath::Min(WheelHubPivots.Num(), MoveComp->Wheels.Num());
	for (int32 Idx = 0; Idx < NumWheels; ++Idx)
	{
		USceneComponent* HubPivot = WheelHubPivots[Idx];
		const UChaosVehicleWheel* SimWheel = MoveComp->Wheels[Idx];
		if (HubPivot == nullptr || SimWheel == nullptr)
		{
			continue;
		}

		const FVector RestingPos = MoveComp->GetWheelLocalRestingLocation(Idx);
		const float SuspOffsetZ = SimWheel->GetSuspensionOffset();
		const float SteerYawDeg = SimWheel->GetSteerAngle();
		const float SpinPitchDeg = SimWheel->GetRotationAngle();

		HubPivot->SetRelativeLocation(RestingPos + FVector(0.0f, 0.0f, SuspOffsetZ));
		// FRotator(Pitch, Yaw, Roll) rotiert zuerst um lokale Y-Achse (Raddrehung) und danach um Z (Lenkeinschlag)
		HubPivot->SetRelativeRotation(FRotator(SpinPitchDeg, SteerYawDeg, 0.0f));
	}
}

void ADDVehicleBase::UpdateFuelAndEngine(const float DeltaSeconds)
{
	if (!bEngineRunning || DeltaSeconds <= 0.0f)
	{
		return;
	}

	if (CurrentFuelLiters <= KINDA_SMALL_NUMBER)
	{
		SetEngineRunning(false);
		return;
	}

	const float EffectiveThrottle = FMath::Clamp(RequestedThrottleInput, 0.0f, 1.0f);
	const float BurnRateLitersPerSec = FMath::Lerp(
		ActiveConfig.IdleFuelBurnLitersPerSec,
		ActiveConfig.FullThrottleFuelBurnLitersPerSec,
		EffectiveThrottle
	);

	CurrentFuelLiters = FMath::Max(0.0f, CurrentFuelLiters - BurnRateLitersPerSec * DeltaSeconds);
	if (CurrentFuelLiters <= KINDA_SMALL_NUMBER)
	{
		SetEngineRunning(false);
	}
}

void ADDVehicleBase::UpdateMudInteraction(const float /*DeltaSeconds*/)
{
	UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement();
	if (MoveComp == nullptr || ChassisCollisionBox == nullptr)
	{
		return;
	}

	float ActiveMudDragCoeff = 0.0f;
	float ActiveMudDepth = 0.0f;
	bool bDetectedMud = false;

	// 1. Overlap mit platzierten ADDMudZoneActor-Feldern pruefen
	TArray<AActor*> OverlappingMudActors;
	ChassisCollisionBox->GetOverlappingActors(OverlappingMudActors, ADDMudZoneActor::StaticClass());
	for (const AActor* Actor : OverlappingMudActors)
	{
		if (const ADDMudZoneActor* MudZone = Cast<ADDMudZoneActor>(Actor))
		{
			bDetectedMud = true;
			ActiveMudDragCoeff = FMath::Max(ActiveMudDragCoeff, MudZone->GetViscousDragCoefficient());
			ActiveMudDepth = FMath::Max(ActiveMudDepth, MudZone->GetMudDepthFactor());
		}
	}

	// 2. Zusaetzlich PhysicalMaterial der Rad-Kontakte pruefen (fuer freie Landscape-/Mesh-Schlammflaechen mit PM_DDMud)
	int32 GroundedWheels = 0;
	int32 MudContactWheels = 0;
	const int32 NumWheels = MoveComp->GetNumWheels();
	for (int32 WheelIdx = 0; WheelIdx < NumWheels; ++WheelIdx)
	{
		const FWheelStatus& Status = MoveComp->GetWheelState(WheelIdx);
		if (Status.bInContact)
		{
			++GroundedWheels;
			if (Status.PhysMaterial.IsValid() && Status.PhysMaterial->Friction < 0.70f)
			{
				++MudContactWheels;
			}
		}
	}

	if (MudContactWheels > 0 && !bDetectedMud)
	{
		bDetectedMud = true;
		ActiveMudDragCoeff = 220.0f;
		ActiveMudDepth = static_cast<float>(MudContactWheels) / static_cast<float>(FMath::Max(1, NumWheels));
	}

	if (bDetectedMud != bIsCurrentlyInMud)
	{
		bIsCurrentlyInMud = bDetectedMud;
		const float TargetFriction = bIsCurrentlyInMud
			? (ActiveConfig.WheelFrictionMultiplier * (1.0f - ActiveConfig.MudExtraGripPenalty))
			: ActiveConfig.WheelFrictionMultiplier;

		for (int32 WheelIdx = 0; WheelIdx < MoveComp->Wheels.Num(); ++WheelIdx)
		{
			MoveComp->SetWheelFrictionMultiplier(WheelIdx, TargetFriction);
		}
	}

	if (bIsCurrentlyInMud && GroundedWheels > 0 && ChassisCollisionBox->IsSimulatingPhysics())
	{
		const FVector WorldVel = ChassisCollisionBox->GetPhysicsLinearVelocity();
		const FVector PlanarVel(WorldVel.X, WorldVel.Y, 0.0f);
		const float PlanarSpeedCmS = PlanarVel.Size();
		if (PlanarSpeedCmS > 5.0f)
		{
			const float GroundedRatio = static_cast<float>(GroundedWheels) / static_cast<float>(FMath::Max(1, NumWheels));
			// In UE Chaos ist F = m * a mit Masse in kg und Beschleunigung in cm/s^2 (1 N = 100 kg*cm/s^2)
			const float DragForceUnits = PlanarSpeedCmS * ActiveMudDragCoeff * ActiveMudDepth * ActiveConfig.MudRollingDragMultiplier * GroundedRatio * 100.0f;
			const FVector ViscousForce = -PlanarVel.GetSafeNormal() * DragForceUnits;
			ChassisCollisionBox->AddForce(ViscousForce);
		}
	}
}

void ADDVehicleBase::UpdateStealthSignatures()
{
	const float PrevNoise = CurrentNoiseSignature;
	const float PrevEM = CurrentEMSignature;

	const float AbsSpeedKmh = FMath::Abs(GetForwardSpeedKmh());
	const float RollingSpeedAlpha = FMath::Clamp(AbsSpeedKmh / 80.0f, 0.0f, 1.0f);
	const float RollingNoise = RollingSpeedAlpha * ActiveConfig.RollingSpeedNoiseMaxSignature;

	if (bEngineRunning)
	{
		const UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement();
		const float RPM = (MoveComp != nullptr) ? MoveComp->GetEngineRotationSpeed() : ActiveConfig.EngineIdleRPM;
		const float RPMDenom = FMath::Max(100.0f, ActiveConfig.MaxEngineRPM - ActiveConfig.EngineIdleRPM);
		const float RPMAlpha = FMath::Clamp((RPM - ActiveConfig.EngineIdleRPM) / RPMDenom, 0.0f, 1.0f);
		const float LoadAlpha = FMath::Max(RPMAlpha, FMath::Clamp(RequestedThrottleInput, 0.0f, 1.0f));

		const float EngineNoise = FMath::Lerp(
			ActiveConfig.EngineIdleNoiseSignature,
			ActiveConfig.EngineFullThrottleNoiseSignature,
			LoadAlpha
		);
		CurrentNoiseSignature = EngineNoise + RollingNoise;
		CurrentEMSignature = ActiveConfig.EngineOnEMSignature + (bHeadlightsOn ? ActiveConfig.HeadlightsOnEMBonus : 0.0f);
	}
	else
	{
		CurrentNoiseSignature = ActiveConfig.EngineOffNoiseSignature + RollingNoise;
		CurrentEMSignature = ActiveConfig.EngineOffEMSignature + (bHeadlightsOn ? ActiveConfig.HeadlightsOnEMBonus : 0.0f);
	}

	if (!FMath::IsNearlyEqual(PrevNoise, CurrentNoiseSignature, 0.01f)
		|| !FMath::IsNearlyEqual(PrevEM, CurrentEMSignature, 0.01f))
	{
		OnVehicleStealthSignatureChanged.Broadcast(CurrentNoiseSignature, CurrentEMSignature);
	}
}

void ADDVehicleBase::UpdateEngineAudio()
{
	if (EngineAudioComponent == nullptr)
	{
		return;
	}

	if (EngineLoopSound != nullptr && EngineAudioComponent->GetSound() != EngineLoopSound)
	{
		EngineAudioComponent->SetSound(EngineLoopSound);
	}

	if (!bEngineRunning || EngineAudioComponent->GetSound() == nullptr)
	{
		if (EngineAudioComponent->IsPlaying())
		{
			EngineAudioComponent->Stop();
		}
		return;
	}

	if (!EngineAudioComponent->IsPlaying())
	{
		EngineAudioComponent->Play();
	}

	const UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement();
	const float RPM = (MoveComp != nullptr) ? MoveComp->GetEngineRotationSpeed() : ActiveConfig.EngineIdleRPM;
	const float RPMDenom = FMath::Max(100.0f, ActiveConfig.MaxEngineRPM - ActiveConfig.EngineIdleRPM);
	const float RPMAlpha = FMath::Clamp((RPM - ActiveConfig.EngineIdleRPM) / RPMDenom, 0.0f, 1.0f);

	EngineAudioComponent->SetPitchMultiplier(FMath::Lerp(0.78f, 1.62f, RPMAlpha));
	EngineAudioComponent->SetVolumeMultiplier(FMath::Lerp(0.55f, 1.0f, FMath::Max(RPMAlpha, RequestedThrottleInput)));
}

void ADDVehicleBase::EnsureInputActionsLoaded()
{
	auto TryLoadAction = [](TObjectPtr<UInputAction>& TargetSlot, const TCHAR* PackagePath, const TCHAR* ObjectPath)
	{
		if (TargetSlot == nullptr && FPackageName::DoesPackageExist(PackagePath))
		{
			TargetSlot = LoadObject<UInputAction>(nullptr, ObjectPath);
		}
	};

	TryLoadAction(ThrottleAction, TEXT("/Game/Input/Actions/IA_VehicleThrottle"), TEXT("/Game/Input/Actions/IA_VehicleThrottle.IA_VehicleThrottle"));
	TryLoadAction(BrakeAction, TEXT("/Game/Input/Actions/IA_VehicleBrake"), TEXT("/Game/Input/Actions/IA_VehicleBrake.IA_VehicleBrake"));
	TryLoadAction(SteerAction, TEXT("/Game/Input/Actions/IA_VehicleSteer"), TEXT("/Game/Input/Actions/IA_VehicleSteer.IA_VehicleSteer"));
	TryLoadAction(HandbrakeAction, TEXT("/Game/Input/Actions/IA_VehicleHandbrake"), TEXT("/Game/Input/Actions/IA_VehicleHandbrake.IA_VehicleHandbrake"));
	TryLoadAction(EngineToggleAction, TEXT("/Game/Input/Actions/IA_VehicleEngineToggle"), TEXT("/Game/Input/Actions/IA_VehicleEngineToggle.IA_VehicleEngineToggle"));
	TryLoadAction(HeadlightsAction, TEXT("/Game/Input/Actions/IA_VehicleHeadlights"), TEXT("/Game/Input/Actions/IA_VehicleHeadlights.IA_VehicleHeadlights"));
	TryLoadAction(ExitVehicleAction, TEXT("/Game/Input/Actions/IA_Interact"), TEXT("/Game/Input/Actions/IA_Interact.IA_Interact"));
	TryLoadAction(LookAction, TEXT("/Game/Input/Actions/IA_Look"), TEXT("/Game/Input/Actions/IA_Look.IA_Look"));
	TryLoadAction(MouseLookAction, TEXT("/Game/Input/Actions/IA_MouseLook"), TEXT("/Game/Input/Actions/IA_MouseLook.IA_MouseLook"));
}

void ADDVehicleBase::HandleThrottleInput(const FInputActionValue& Value)
{
	RequestedThrottleInput = FMath::Clamp(Value.Get<float>(), 0.0f, 1.0f);
	if (UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		if (bEngineRunning && RequestedThrottleInput > KINDA_SMALL_NUMBER)
		{
			MoveComp->WakeVehicleRigidBody();
		}
		MoveComp->SetThrottleInput(bEngineRunning ? RequestedThrottleInput : 0.0f);
	}
}

void ADDVehicleBase::HandleThrottleReleased(const FInputActionValue& /*Value*/)
{
	RequestedThrottleInput = 0.0f;
	if (UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		MoveComp->SetThrottleInput(0.0f);
	}
}

void ADDVehicleBase::HandleBrakeInput(const FInputActionValue& Value)
{
	RequestedBrakeInput = FMath::Clamp(Value.Get<float>(), 0.0f, 1.0f);
	if (UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		if (RequestedBrakeInput > KINDA_SMALL_NUMBER)
		{
			MoveComp->WakeVehicleRigidBody();
		}
		MoveComp->SetBrakeInput(RequestedBrakeInput);
	}
}

void ADDVehicleBase::HandleBrakeReleased(const FInputActionValue& /*Value*/)
{
	RequestedBrakeInput = 0.0f;
	if (UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		MoveComp->SetBrakeInput(0.0f);
	}
}

void ADDVehicleBase::HandleSteerInput(const FInputActionValue& Value)
{
	const float SteerVal = FMath::Clamp(Value.Get<float>(), -1.0f, 1.0f);
	if (UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		if (FMath::Abs(SteerVal) > KINDA_SMALL_NUMBER)
		{
			MoveComp->WakeVehicleRigidBody();
		}
		MoveComp->SetSteeringInput(SteerVal);
	}
}

void ADDVehicleBase::HandleSteerReleased(const FInputActionValue& /*Value*/)
{
	if (UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		MoveComp->SetSteeringInput(0.0f);
	}
}

void ADDVehicleBase::HandleHandbrakePressed(const FInputActionValue& /*Value*/)
{
	if (UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		MoveComp->SetHandbrakeInput(true);
	}
}

void ADDVehicleBase::HandleHandbrakeReleased(const FInputActionValue& /*Value*/)
{
	if (UDDChaosWheeledVehicleMovementComponent* MoveComp = GetDDVehicleMovement())
	{
		MoveComp->WakeVehicleRigidBody();
		MoveComp->SetHandbrakeInput(false);
	}
}

void ADDVehicleBase::HandleEngineToggleInput(const FInputActionValue& /*Value*/)
{
	ToggleEngine();
}

void ADDVehicleBase::HandleHeadlightsInput(const FInputActionValue& /*Value*/)
{
	ToggleHeadlights();
}

void ADDVehicleBase::HandleExitVehicleInput(const FInputActionValue& /*Value*/)
{
	if (VehicleAccessComponent != nullptr)
	{
		VehicleAccessComponent->TryExitForController(GetController());
	}
}

void ADDVehicleBase::HandleLookInput(const FInputActionValue& Value)
{
	const FVector2D LookVec = Value.Get<FVector2D>();
	AddControllerYawInput(LookVec.X);
	AddControllerPitchInput(LookVec.Y);
}
