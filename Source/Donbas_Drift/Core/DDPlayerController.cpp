// Copyright Donbass Drift Team. All Rights Reserved.

#include "Core/DDPlayerController.h"
#include "Character/DDCharacter.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Misc/PackageName.h"

ADDPlayerController::ADDPlayerController()
{
	bAutoManageActiveCameraTarget = false;
}

void ADDPlayerController::BeginPlay()
{
	if (OnFootMappingContext == nullptr)
	{
		if (FPackageName::DoesPackageExist(TEXT("/Game/Input/IMC_DDOnFoot")))
		{
			OnFootMappingContext = LoadObject<UInputMappingContext>(nullptr, TEXT("/Game/Input/IMC_DDOnFoot.IMC_DDOnFoot"));
		}
		if (OnFootMappingContext == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Input/IMC_Default")))
		{
			OnFootMappingContext = LoadObject<UInputMappingContext>(nullptr, TEXT("/Game/Input/IMC_Default.IMC_Default"));
		}
	}

	if (InVehicleMappingContext == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Input/IMC_DDInVehicle")))
	{
		InVehicleMappingContext = LoadObject<UInputMappingContext>(nullptr, TEXT("/Game/Input/IMC_DDInVehicle.IMC_DDInVehicle"));
	}

	Super::BeginPlay();
	RefreshInputMappingContextForPawn(GetPawn());
}

void ADDPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	RefreshInputMappingContextForPawn(InPawn);

	if (InPawn != nullptr)
	{
		const bool bIsOnFoot = InPawn->IsA<ADDCharacter>();
		const FRotator AlignedRotation(
			bIsOnFoot ? 0.0f : DefaultVehicleCameraPitchDegrees,
			InPawn->GetActorRotation().Yaw,
			0.0f
		);
		SetControlRotation(AlignedRotation);

		const float BlendTime = bHasCompletedInitialPossess ? VehicleCameraBlendTimeSeconds : 0.0f;
		SetViewTargetWithBlend(InPawn, BlendTime, VTBlend_Cubic, 1.5f, true);
		bHasCompletedInitialPossess = true;
	}
}

void ADDPlayerController::RefreshInputMappingContextForPawn(const APawn* TargetPawn)
{
	if (OnFootMappingContext == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Input/IMC_DDOnFoot")))
	{
		OnFootMappingContext = LoadObject<UInputMappingContext>(nullptr, TEXT("/Game/Input/IMC_DDOnFoot.IMC_DDOnFoot"));
	}
	if (InVehicleMappingContext == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Input/IMC_DDInVehicle")))
	{
		InVehicleMappingContext = LoadObject<UInputMappingContext>(nullptr, TEXT("/Game/Input/IMC_DDInVehicle.IMC_DDInVehicle"));
	}

	const ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (LocalPlayer == nullptr)
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	if (InputSubsystem == nullptr)
	{
		return;
	}

	const bool bIsOnFoot = (TargetPawn == nullptr) || TargetPawn->IsA<ADDCharacter>();

	if (bIsOnFoot)
	{
		if (InVehicleMappingContext != nullptr)
		{
			InputSubsystem->RemoveMappingContext(InVehicleMappingContext);
		}
		if (OnFootMappingContext != nullptr && !InputSubsystem->HasMappingContext(OnFootMappingContext))
		{
			InputSubsystem->AddMappingContext(OnFootMappingContext, OnFootContextPriority);
		}
	}
	else
	{
		if (OnFootMappingContext != nullptr)
		{
			InputSubsystem->RemoveMappingContext(OnFootMappingContext);
		}
		if (InVehicleMappingContext != nullptr)
		{
			if (!InputSubsystem->HasMappingContext(InVehicleMappingContext))
			{
				InputSubsystem->AddMappingContext(InVehicleMappingContext, InVehicleContextPriority);
			}
		}
		else if (OnFootMappingContext != nullptr && !InputSubsystem->HasMappingContext(OnFootMappingContext))
		{
			InputSubsystem->AddMappingContext(OnFootMappingContext, OnFootContextPriority);
		}
	}
}
