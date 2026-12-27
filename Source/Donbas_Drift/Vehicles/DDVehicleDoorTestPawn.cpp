// Copyright Donbass Drift Team. All Rights Reserved.

#include "Vehicles/DDVehicleDoorTestPawn.h"
#include "Camera/CameraComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Core/DDTypes.h"
#include "Engine/StaticMesh.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "Internationalization/Text.h"
#include "Materials/MaterialInterface.h"
#include "Misc/PackageName.h"
#include "UObject/ConstructorHelpers.h"
#include "Vehicles/DDVehicleAccessComponent.h"

ADDVehicleDoorTestPawn::ADDVehicleDoorTestPawn()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* GroundRoot = CreateDefaultSubobject<USceneComponent>(TEXT("GroundRoot"));
	SetRootComponent(GroundRoot);

	// /Engine/BasicShapes/Cube ist 100x100x100 cm mit Pivot im Zentrum (0,0,0)
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BasicCubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> HullMatFinder(
		TEXT("/Game/LevelPrototyping/Materials/MI_PrototypeGrid_Gray_02.MI_PrototypeGrid_Gray_02")
	);
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> DoorMatFinder(
		TEXT("/Game/LevelPrototyping/Materials/MI_PrototypeGrid_TopDark.MI_PrototypeGrid_TopDark")
	);

	// 1:1 UAZ-452 "Buchanka" Karosserie (452 x 194 x 165 cm, 45 cm Bodenfreiheit -> Gesamthoehe 210 cm)
	HullMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HullMesh"));
	HullMesh->SetupAttachment(GroundRoot);
	HullMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 127.5f));
	HullMesh->SetRelativeScale3D(FVector(4.52f, 1.94f, 1.65f));
	HullMesh->SetCollisionProfileName(TEXT("BlockAll"));

	auto SetupDoorVisual = [&](
		TObjectPtr<UStaticMeshComponent>& CompSlot,
		const TCHAR* CompName,
		const FVector& RelLoc,
		const FVector& RelScale)
	{
		CompSlot = CreateDefaultSubobject<UStaticMeshComponent>(CompName);
		CompSlot->SetupAttachment(GroundRoot);
		CompSlot->SetRelativeLocation(RelLoc);
		CompSlot->SetRelativeScale3D(RelScale);
		CompSlot->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		if (BasicCubeFinder.Succeeded())
		{
			CompSlot->SetStaticMesh(BasicCubeFinder.Object);
		}
		if (DoorMatFinder.Succeeded())
		{
			CompSlot->SetMaterial(0, DoorMatFinder.Object);
		}
	};

	if (BasicCubeFinder.Succeeded())
	{
		HullMesh->SetStaticMesh(BasicCubeFinder.Object);
	}
	if (HullMatFinder.Succeeded())
	{
		HullMesh->SetMaterial(0, HullMatFinder.Object);
	}

	// 4 klar erkennbare Tür-Markierungen an den realen Buchanka-Türpositionen
	SetupDoorVisual(DoorMarkerFrontLeft,  TEXT("DoorMarker_DriverFL"),    FVector(125.0f, -99.0f, 120.0f), FVector(0.85f, 0.06f, 1.35f));
	SetupDoorVisual(DoorMarkerFrontRight, TEXT("DoorMarker_PassengerFR"), FVector(125.0f,  99.0f, 120.0f), FVector(0.85f, 0.06f, 1.35f));
	SetupDoorVisual(DoorMarkerSideRight,  TEXT("DoorMarker_CargoSideR"),  FVector(-20.0f,  99.0f, 120.0f), FVector(0.90f, 0.06f, 1.35f));
	SetupDoorVisual(DoorMarkerRearBack,   TEXT("DoorMarker_CargoRear"),   FVector(-228.0f,  0.0f, 120.0f), FVector(0.06f, 1.15f, 1.35f));

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GroundRoot);
	CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 160.0f));
	CameraBoom->TargetArmLength = 540.0f;
	CameraBoom->bUsePawnControlRotation = true;

	OrbitCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("OrbitCamera"));
	OrbitCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	OrbitCamera->bUsePawnControlRotation = false;

	VehicleAccessComponent = CreateDefaultSubobject<UDDVehicleAccessComponent>(TEXT("VehicleAccessComponent"));

	static ConstructorHelpers::FObjectFinder<UInputAction> LookFinder(TEXT("/Game/Input/Actions/IA_Look.IA_Look"));
	if (LookFinder.Succeeded())
	{
		LookAction = LookFinder.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> MouseLookFinder(TEXT("/Game/Input/Actions/IA_MouseLook.IA_MouseLook"));
	if (MouseLookFinder.Succeeded())
	{
		MouseLookAction = MouseLookFinder.Object;
	}
}

void ADDVehicleDoorTestPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (ExitVehicleAction == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Input/Actions/IA_Interact")))
	{
		ExitVehicleAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/Actions/IA_Interact.IA_Interact"));
	}

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (LookAction != nullptr)
		{
			EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &ADDVehicleDoorTestPawn::HandleLookInput);
		}
		if (MouseLookAction != nullptr)
		{
			EIC->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ADDVehicleDoorTestPawn::HandleLookInput);
		}
		if (ExitVehicleAction != nullptr)
		{
			EIC->BindAction(ExitVehicleAction, ETriggerEvent::Started, this, &ADDVehicleDoorTestPawn::HandleExitInput);
		}
	}
}

bool ADDVehicleDoorTestPawn::CanInteract_Implementation(const ADDCharacter* /*InteractingCharacter*/) const
{
	return (VehicleAccessComponent != nullptr) && VehicleAccessComponent->HasAvailableDoor();
}

FText ADDVehicleDoorTestPawn::GetInteractionPromptText_Implementation(const ADDCharacter* /*InteractingCharacter*/) const
{
	return FText::FromStringTable(DDStringTables::UI(), TEXT("UI_PROMPT_ENTER_VEHICLE"));
}

bool ADDVehicleDoorTestPawn::Interact_Implementation(ADDCharacter* InteractingCharacter)
{
	if (VehicleAccessComponent == nullptr)
	{
		return false;
	}

	return VehicleAccessComponent->TryEnterVehicle(InteractingCharacter);
}

void ADDVehicleDoorTestPawn::HandleLookInput(const FInputActionValue& Value)
{
	const FVector2D LookVec = Value.Get<FVector2D>();
	if (Controller != nullptr)
	{
		AddControllerYawInput(LookVec.X);
		AddControllerPitchInput(LookVec.Y);
	}
}

void ADDVehicleDoorTestPawn::HandleExitInput()
{
	if (VehicleAccessComponent != nullptr)
	{
		VehicleAccessComponent->TryExitForController(GetController());
	}
}
