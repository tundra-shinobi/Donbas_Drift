// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DDPlayerController.generated.h"

class UInputMappingContext;

/**
 * Zentrale PlayerController-Klasse fuer Donbass Drift.
 * Schaltet Enhanced-Input-Mapping-Contexts sauber zwischen Zu-Fuss- und Fahrzeug-Steuerung um.
 */
UCLASS()
class DONBAS_DRIFT_API ADDPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ADDPlayerController();

	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

	/** Aktiviert je nach besessenem Pawn den Fussgaenger- oder Fahrzeug-InputMappingContext. */
	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Input")
	void RefreshInputMappingContextForPawn(const APawn* TargetPawn);

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputMappingContext> OnFootMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputMappingContext> InVehicleMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	int32 OnFootContextPriority = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	int32 InVehicleContextPriority = 10;

	/** Dauer des weichen Kamera-Uebergangs beim Ein- und Aussteigen (Sekunden). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Camera", meta = (ClampMin = "0.0", ClampMax = "2.0"))
	float VehicleCameraBlendTimeSeconds = 0.32f;

	/** Leichte Anfangs-Neigung der Fahrzeug-Verfolgerkamera beim Einsteigen (Grad). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Camera")
	float DefaultVehicleCameraPitchDegrees = -12.0f;

private:
	bool bHasCompletedInitialPossess = false;
};
