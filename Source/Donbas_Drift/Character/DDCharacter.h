// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Character/DDCharacterTypes.h"
#include "DDCharacter.generated.h"

class APawn;
class UCameraComponent;
class UDataTable;
class UDDInjuryComponent;
class UDDVehicleAccessComponent;
class UInputAction;
class USpringArmComponent;
struct FInputActionValue;

/**
 * Spielbarer C++20 Third-Person-Charakter fuer Donbass Drift (M1-03):
 * Enhanced Input (Gehen, Sprinten, Ducken, Interagieren [E]), datengetriebenes
 * 3-Stufen-Verletzungssystem (UDDInjuryComponent) und mehrtueriger Fahrzeug-Ein-/Ausstieg.
 */
UCLASS()
class DONBAS_DRIFT_API ADDCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ADDCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;
	virtual void OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;

	/** Wird von UDDVehicleAccessComponent beim Einsteigen aufgerufen. */
	void NotifyEnteredVehicle(
		APawn* VehiclePawn,
		UDDVehicleAccessComponent* AccessComp,
		FName EnteredDoorId,
		const FVector& LocalSeatOffsetCm,
		const FRotator& LocalSeatRotation
	);

	/** Wird von UDDVehicleAccessComponent beim Aussteigen aufgerufen. */
	void NotifyExitedVehicle(const FTransform& SafeExitWorldTransform);

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Character")
	UDDInjuryComponent* GetInjuryComponent() const { return InjuryComponent; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Character")
	bool IsSeatedInVehicle() const { return CurrentVehicleAccess.IsValid(); }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Character")
	bool IsSprinting() const { return bIsCurrentlySprinting; }

	float GetStandingCapsuleHalfHeightCm() const { return MovementConfig.StandingCapsuleHalfHeightCm; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Injury")
	TObjectPtr<UDDInjuryComponent> InjuryComponent;

	/** DataTable fuer Bewegung, Kapsel, Kamera und Interaktion (DT_CharacterMovement). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Config")
	TObjectPtr<UDataTable> MovementConfigTable;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Config")
	FName MovementConfigRowName = FName(TEXT("DefaultPlayer"));

	/** Solange ABP_Unarmed kein eigenes Crouch-AnimAsset besitzt, skaliert das Mannequin in der Hocke sauber auf Kapselhoehe. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Config")
	bool bUseProvisionalCrouchMeshScale = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Config")
	float CharacterRotationRateYaw = 520.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Config")
	float CameraLagSpeed = 16.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> MouseLookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> InteractAction;

private:
	void LoadMovementConfigFromData();
	void ApplyMovementConfigToComponents();
	void RefreshEffectiveMovementSpeeds();

	void HandleMoveInput(const FInputActionValue& Value);
	void HandleLookInput(const FInputActionValue& Value);
	void HandleSprintStarted();
	void HandleSprintCompleted();
	void HandleCrouchToggled();
	void HandleInteractStarted();

	AActor* FindBestInteractableTarget() const;

	UFUNCTION()
	void HandleInjuryStateChanged(EDDInjuryState PreviousState, EDDInjuryState NewState);

	FDDCharacterMovementRow MovementConfig;
	bool bWantsToSprint = false;
	bool bIsCurrentlySprinting = false;
	float CurrentMeshScaleZ = 1.0f;

	TWeakObjectPtr<UDDVehicleAccessComponent> CurrentVehicleAccess;
	FName ActiveVehicleDoorId = NAME_None;
};
