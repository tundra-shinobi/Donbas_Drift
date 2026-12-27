// Copyright Donbass Drift Team. All Rights Reserved.

#include "Character/DDCharacter.h"
#include "Camera/CameraComponent.h"
#include "Character/DDInjuryComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Core/DDInteractableInterface.h"
#include "Donbas_Drift.h"
#include "Engine/DataTable.h"
#include "Engine/OverlapResult.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "Misc/FileHelper.h"
#include "Misc/PackageName.h"
#include "Misc/Paths.h"
#include "UObject/ConstructorHelpers.h"
#include "Vehicles/DDVehicleAccessComponent.h"

ADDCharacter::ADDCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->InitCapsuleSize(MovementConfig.CapsuleRadiusCm, MovementConfig.StandingCapsuleHalfHeightCm);
	}

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->bOrientRotationToMovement = true;
		MoveComp->RotationRate = FRotator(0.0f, CharacterRotationRateYaw, 0.0f);
		MoveComp->NavAgentProps.bCanCrouch = true;
		MoveComp->bCanWalkOffLedgesWhenCrouching = true;
		MoveComp->SetCrouchedHalfHeight(MovementConfig.CrouchedCapsuleHalfHeightCm);
		MoveComp->MaxWalkSpeed = MovementConfig.BaseWalkSpeedCmPerSec;
		MoveComp->MaxWalkSpeedCrouched = MovementConfig.BaseCrouchSpeedCmPerSec;
	}

	// Standard UE5-Mannequin (1:1-Proportionen gemaess AGENTS.md Upgrade-Pfad B -> A)
	if (USkeletalMeshComponent* CharMesh = GetMesh())
	{
		static ConstructorHelpers::FObjectFinder<USkeletalMesh> MannequinFinder(
			TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple")
		);
		if (MannequinFinder.Succeeded())
		{
			CharMesh->SetSkeletalMeshAsset(MannequinFinder.Object);
		}

		static ConstructorHelpers::FClassFinder<UAnimInstance> AnimBPFinder(
			TEXT("/Game/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed")
		);
		if (AnimBPFinder.Succeeded())
		{
			CharMesh->SetAnimInstanceClass(AnimBPFinder.Class);
		}

		CharMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -MovementConfig.StandingCapsuleHalfHeightCm));
		CharMesh->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
	}

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, MovementConfig.StandingCameraArmOffsetZCm));
	CameraBoom->TargetArmLength = MovementConfig.CameraArmLengthCm;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = CameraLagSpeed;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	InjuryComponent = CreateDefaultSubobject<UDDInjuryComponent>(TEXT("InjuryComponent"));

	static ConstructorHelpers::FObjectFinder<UInputAction> MoveFinder(TEXT("/Game/Input/Actions/IA_Move.IA_Move"));
	if (MoveFinder.Succeeded())
	{
		MoveAction = MoveFinder.Object;
	}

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

void ADDCharacter::BeginPlay()
{
	if (MovementConfigTable == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Data/Balancing/DT_CharacterMovement")))
	{
		MovementConfigTable = LoadObject<UDataTable>(
			nullptr,
			TEXT("/Game/Data/Balancing/DT_CharacterMovement.DT_CharacterMovement")
		);
	}

	Super::BeginPlay();

	LoadMovementConfigFromData();
	ApplyMovementConfigToComponents();

	if (InjuryComponent != nullptr)
	{
		InjuryComponent->OnInjuryStateChanged.AddDynamic(this, &ADDCharacter::HandleInjuryStateChanged);
		InjuryComponent->InitializeHealthConfig(MovementConfig.MaxHealth);
	}

	RefreshEffectiveMovementSpeeds();
}

void ADDCharacter::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CurrentVehicleAccess.IsValid())
	{
		return;
	}

	// Fluessige Kamera- und Mannequin-Interpolation zwischen Stehen (180 cm) und Ducken (116 cm)
	const float InterpSpeed = FMath::Max(1.0f, MovementConfig.CrouchInterpSpeed);

	if (CameraBoom != nullptr)
	{
		const float TargetArmZ = bIsCrouched
			? MovementConfig.CrouchedCameraArmOffsetZCm
			: MovementConfig.StandingCameraArmOffsetZCm;
		FVector ArmLoc = CameraBoom->GetRelativeLocation();
		ArmLoc.Z = FMath::FInterpTo(ArmLoc.Z, TargetArmZ, DeltaTime, InterpSpeed);
		CameraBoom->SetRelativeLocation(ArmLoc);
	}

	if (bUseProvisionalCrouchMeshScale)
	{
		if (USkeletalMeshComponent* CharMesh = GetMesh())
		{
			const float TargetScaleZ = bIsCrouched ? MovementConfig.CrouchVisualMeshScaleZ : 1.0f;
			CurrentMeshScaleZ = FMath::FInterpTo(CurrentMeshScaleZ, TargetScaleZ, DeltaTime, InterpSpeed);
			CharMesh->SetRelativeScale3D(FVector(1.0f, 1.0f, CurrentMeshScaleZ));
		}
	}
}

void ADDCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (SprintAction == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Input/Actions/IA_Sprint")))
	{
		SprintAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/Actions/IA_Sprint.IA_Sprint"));
	}
	if (CrouchAction == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Input/Actions/IA_Crouch")))
	{
		CrouchAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/Actions/IA_Crouch.IA_Crouch"));
	}
	if (InteractAction == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Input/Actions/IA_Interact")))
	{
		InteractAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/Actions/IA_Interact.IA_Interact"));
	}

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EIC == nullptr)
	{
		return;
	}

	if (MoveAction != nullptr)
	{
		EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ADDCharacter::HandleMoveInput);
	}
	if (LookAction != nullptr)
	{
		EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &ADDCharacter::HandleLookInput);
	}
	if (MouseLookAction != nullptr)
	{
		EIC->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ADDCharacter::HandleLookInput);
	}
	if (SprintAction != nullptr)
	{
		EIC->BindAction(SprintAction, ETriggerEvent::Started, this, &ADDCharacter::HandleSprintStarted);
		EIC->BindAction(SprintAction, ETriggerEvent::Completed, this, &ADDCharacter::HandleSprintCompleted);
		EIC->BindAction(SprintAction, ETriggerEvent::Canceled, this, &ADDCharacter::HandleSprintCompleted);
	}
	if (CrouchAction != nullptr)
	{
		EIC->BindAction(CrouchAction, ETriggerEvent::Started, this, &ADDCharacter::HandleCrouchToggled);
	}
	if (InteractAction != nullptr)
	{
		EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &ADDCharacter::HandleInteractStarted);
	}
}

void ADDCharacter::OnStartCrouch(const float HalfHeightAdjust, const float ScaledHalfHeightAdjust)
{
	Super::OnStartCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);
	bWantsToSprint = false;
	RefreshEffectiveMovementSpeeds();
}

void ADDCharacter::OnEndCrouch(const float HalfHeightAdjust, const float ScaledHalfHeightAdjust)
{
	Super::OnEndCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);
	RefreshEffectiveMovementSpeeds();
}

void ADDCharacter::NotifyEnteredVehicle(
	APawn* VehiclePawn,
	UDDVehicleAccessComponent* AccessComp,
	const FName EnteredDoorId,
	const FVector& LocalSeatOffsetCm,
	const FRotator& LocalSeatRotation)
{
	if (VehiclePawn == nullptr || AccessComp == nullptr)
	{
		return;
	}

	bWantsToSprint = false;
	if (bIsCrouched)
	{
		UnCrouch();
	}

	CurrentVehicleAccess = AccessComp;
	ActiveVehicleDoorId = EnteredDoorId;

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->StopMovementImmediately();
		MoveComp->DisableMovement();
	}

	SetActorEnableCollision(false);
	AttachToActor(VehiclePawn, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	SetActorRelativeLocation(LocalSeatOffsetCm);
	SetActorRelativeRotation(LocalSeatRotation);

	if (bUseProvisionalCrouchMeshScale)
	{
		if (USkeletalMeshComponent* CharMesh = GetMesh())
		{
			CurrentMeshScaleZ = MovementConfig.CrouchVisualMeshScaleZ;
			CharMesh->SetRelativeScale3D(FVector(1.0f, 1.0f, CurrentMeshScaleZ));
		}
	}
}

void ADDCharacter::NotifyExitedVehicle(const FTransform& SafeExitWorldTransform)
{
	CurrentVehicleAccess.Reset();
	ActiveVehicleDoorId = NAME_None;

	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	SetActorLocationAndRotation(
		SafeExitWorldTransform.GetLocation(),
		SafeExitWorldTransform.Rotator(),
		false,
		nullptr,
		ETeleportType::TeleportPhysics
	);
	SetActorEnableCollision(true);

	if (bUseProvisionalCrouchMeshScale)
	{
		if (USkeletalMeshComponent* CharMesh = GetMesh())
		{
			CurrentMeshScaleZ = 1.0f;
			CharMesh->SetRelativeScale3D(FVector::OneVector);
		}
	}

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->SetMovementMode(MOVE_Walking);
	}

	RefreshEffectiveMovementSpeeds();
}

void ADDCharacter::LoadMovementConfigFromData()
{
	bool bLoadedFromTable = false;

	if (MovementConfigTable != nullptr)
	{
		if (const FDDCharacterMovementRow* Row = MovementConfigTable->FindRow<FDDCharacterMovementRow>(
			MovementConfigRowName,
			TEXT("ADDCharacter::LoadMovementConfigFromData"),
			false))
		{
			MovementConfig = *Row;
			bLoadedFromTable = true;
		}
	}

	if (!bLoadedFromTable)
	{
		const FString CsvPath = FPaths::Combine(
			FPaths::ProjectContentDir(),
			TEXT("Data/Balancing/DT_CharacterMovement.csv")
		);
		FString CsvContent;
		if (FFileHelper::LoadFileToString(CsvContent, *CsvPath))
		{
			UDataTable* TempTable = NewObject<UDataTable>(GetTransientPackage());
			TempTable->RowStruct = FDDCharacterMovementRow::StaticStruct();
			TempTable->CreateTableFromCSVString(CsvContent);
			if (const FDDCharacterMovementRow* Row = TempTable->FindRow<FDDCharacterMovementRow>(
				MovementConfigRowName,
				TEXT("ADDCharacter::CSVFallback"),
				false))
			{
				MovementConfig = *Row;
			}
		}
	}
}

void ADDCharacter::ApplyMovementConfigToComponents()
{
	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCapsuleSize(MovementConfig.CapsuleRadiusCm, MovementConfig.StandingCapsuleHalfHeightCm, true);
	}

	if (USkeletalMeshComponent* CharMesh = GetMesh())
	{
		CharMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -MovementConfig.StandingCapsuleHalfHeightCm));
	}

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->SetCrouchedHalfHeight(MovementConfig.CrouchedCapsuleHalfHeightCm);
		MoveComp->RotationRate = FRotator(0.0f, CharacterRotationRateYaw, 0.0f);
	}

	if (CameraBoom != nullptr)
	{
		CameraBoom->TargetArmLength = MovementConfig.CameraArmLengthCm;
		CameraBoom->CameraLagSpeed = CameraLagSpeed;
		CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, MovementConfig.StandingCameraArmOffsetZCm));
	}
}

void ADDCharacter::RefreshEffectiveMovementSpeeds()
{
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	if (MoveComp == nullptr)
	{
		return;
	}

	const bool bSprintPermitted = (InjuryComponent == nullptr) || InjuryComponent->IsSprintAllowed();
	if (!bSprintPermitted)
	{
		bWantsToSprint = false;
	}

	bIsCurrentlySprinting = bWantsToSprint && !bIsCrouched && bSprintPermitted;

	const float WalkMultiplier = (InjuryComponent != nullptr) ? InjuryComponent->GetWalkSpeedMultiplier() : 1.0f;
	const float CrouchMultiplier = (InjuryComponent != nullptr) ? InjuryComponent->GetCrouchSpeedMultiplier() : 1.0f;

	const float StandingBaseSpeed = bIsCurrentlySprinting
		? MovementConfig.BaseSprintSpeedCmPerSec
		: MovementConfig.BaseWalkSpeedCmPerSec;

	MoveComp->MaxWalkSpeed = StandingBaseSpeed * WalkMultiplier;
	MoveComp->MaxWalkSpeedCrouched = MovementConfig.BaseCrouchSpeedCmPerSec * CrouchMultiplier;
}

void ADDCharacter::HandleMoveInput(const FInputActionValue& Value)
{
	if (Controller == nullptr || CurrentVehicleAccess.IsValid())
	{
		return;
	}

	const FVector2D MoveVec = Value.Get<FVector2D>();
	const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
	const FVector ForwardDir = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDir = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDir, MoveVec.Y);
	AddMovementInput(RightDir, MoveVec.X);
}

void ADDCharacter::HandleLookInput(const FInputActionValue& Value)
{
	if (Controller == nullptr)
	{
		return;
	}

	const FVector2D LookVec = Value.Get<FVector2D>();
	AddControllerYawInput(LookVec.X);
	AddControllerPitchInput(LookVec.Y);
}

void ADDCharacter::HandleSprintStarted()
{
	if (CurrentVehicleAccess.IsValid())
	{
		return;
	}

	if (InjuryComponent != nullptr && !InjuryComponent->IsSprintAllowed())
	{
		bWantsToSprint = false;
		RefreshEffectiveMovementSpeeds();
		return;
	}

	if (bIsCrouched)
	{
		UnCrouch();
	}

	bWantsToSprint = true;
	RefreshEffectiveMovementSpeeds();
}

void ADDCharacter::HandleSprintCompleted()
{
	bWantsToSprint = false;
	RefreshEffectiveMovementSpeeds();
}

void ADDCharacter::HandleCrouchToggled()
{
	if (CurrentVehicleAccess.IsValid())
	{
		return;
	}

	if (bIsCrouched)
	{
		UnCrouch();
	}
	else
	{
		bWantsToSprint = false;
		Crouch();
	}

	RefreshEffectiveMovementSpeeds();
}

void ADDCharacter::HandleInteractStarted()
{
	if (CurrentVehicleAccess.IsValid())
	{
		CurrentVehicleAccess->TryExitOccupant(this);
		return;
	}

	AActor* InteractTarget = FindBestInteractableTarget();
	if (InteractTarget != nullptr)
	{
		IDDInteractableInterface::Execute_Interact(InteractTarget, this);
	}
}

AActor* ADDCharacter::FindBestInteractableTarget() const
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return nullptr;
	}

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(DDCharacterInteractTrace), false, this);

	// 1) Gerichteter Sphere-Sweep entlang der Kamerablickrichtung
	const FVector EyeStart = (FollowCamera != nullptr)
		? FollowCamera->GetComponentLocation()
		: (GetActorLocation() + FVector(0.0f, 0.0f, 55.0f));
	const FVector AimDir = (FollowCamera != nullptr)
		? FollowCamera->GetForwardVector()
		: GetActorForwardVector();
	const float CameraToCapsuleDist = (FollowCamera != nullptr)
		? FVector::Dist(EyeStart, GetActorLocation())
		: 0.0f;
	const FVector TraceEnd = EyeStart + AimDir * (CameraToCapsuleDist + MovementConfig.InteractionTraceDistanceCm);

	TArray<FHitResult> SweepHits;
	World->SweepMultiByChannel(
		SweepHits,
		EyeStart,
		TraceEnd,
		FQuat::Identity,
		ECC_Visibility,
		FCollisionShape::MakeSphere(MovementConfig.InteractionSphereRadiusCm),
		QueryParams
	);

	for (const FHitResult& Hit : SweepHits)
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor != nullptr && HitActor->Implements<UDDInteractableInterface>())
		{
			if (IDDInteractableInterface::Execute_CanInteract(HitActor, this))
			{
				return HitActor;
			}
		}
	}

	// 2) Umgebungs-Overlap direkt um den Charakter (fuer bequemes Einsteigen neben einer Fahrzeugtuer)
	TArray<FOverlapResult> Overlaps;
	World->OverlapMultiByChannel(
		Overlaps,
		GetActorLocation(),
		FQuat::Identity,
		ECC_Visibility,
		FCollisionShape::MakeSphere(MovementConfig.InteractionTraceDistanceCm * 0.85f),
		QueryParams
	);

	AActor* ClosestInteractable = nullptr;
	float ClosestDistSq = TNumericLimits<float>::Max();

	for (const FOverlapResult& Overlap : Overlaps)
	{
		AActor* Candidate = Overlap.GetActor();
		if (Candidate != nullptr && Candidate->Implements<UDDInteractableInterface>())
		{
			if (IDDInteractableInterface::Execute_CanInteract(Candidate, this))
			{
				const float DistSq = FVector::DistSquared(GetActorLocation(), Candidate->GetActorLocation());
				if (DistSq < ClosestDistSq)
				{
					ClosestDistSq = DistSq;
					ClosestInteractable = Candidate;
				}
			}
		}
	}

	return ClosestInteractable;
}

void ADDCharacter::HandleInjuryStateChanged(const EDDInjuryState /*PreviousState*/, const EDDInjuryState /*NewState*/)
{
	RefreshEffectiveMovementSpeeds();
}
