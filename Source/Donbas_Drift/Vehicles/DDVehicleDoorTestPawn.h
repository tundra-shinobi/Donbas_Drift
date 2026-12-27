// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Core/DDInteractableInterface.h"
#include "DDVehicleDoorTestPawn.generated.h"

class UCameraComponent;
class UDDVehicleAccessComponent;
class UInputAction;
class USpringArmComponent;
class UStaticMeshComponent;
struct FInputActionValue;

/**
 * Statischer 1:1-Buchanka-Greybox-Pawn (ohne Chaos-Fahrphysik aus M1-04)
 * zum isolierten Testen des Ein- und Aussteigens an beliebigen Fahrzeugtueren (M1-03 AK #3).
 */
UCLASS()
class DONBAS_DRIFT_API ADDVehicleDoorTestPawn : public APawn, public IDDInteractableInterface
{
	GENERATED_BODY()

public:
	ADDVehicleDoorTestPawn();

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	//~ Begin IDDInteractableInterface
	virtual bool CanInteract_Implementation(const ADDCharacter* InteractingCharacter) const override;
	virtual FText GetInteractionPromptText_Implementation(const ADDCharacter* InteractingCharacter) const override;
	virtual bool Interact_Implementation(ADDCharacter* InteractingCharacter) override;
	//~ End IDDInteractableInterface

	UDDVehicleAccessComponent* GetVehicleAccessComponent() const { return VehicleAccessComponent; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Test Vehicle")
	TObjectPtr<UStaticMeshComponent> HullMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Test Vehicle")
	TObjectPtr<UStaticMeshComponent> DoorMarkerFrontLeft;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Test Vehicle")
	TObjectPtr<UStaticMeshComponent> DoorMarkerFrontRight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Test Vehicle")
	TObjectPtr<UStaticMeshComponent> DoorMarkerSideRight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Test Vehicle")
	TObjectPtr<UStaticMeshComponent> DoorMarkerRearBack;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Test Vehicle")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Test Vehicle")
	TObjectPtr<UCameraComponent> OrbitCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Test Vehicle")
	TObjectPtr<UDDVehicleAccessComponent> VehicleAccessComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> MouseLookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> ExitVehicleAction;

private:
	void HandleLookInput(const FInputActionValue& Value);
	void HandleExitInput();
};
