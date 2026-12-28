// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "WheeledVehiclePawn.h"
#include "Core/DDInteractableInterface.h"
#include "InputActionValue.h"
#include "Vehicles/DDVehicleTypes.h"
#include "DDVehicleBase.generated.h"

class UAudioComponent;
class UBoxComponent;
class UCameraComponent;
class UChaosVehicleWheel;
class UDataTable;
class UDDChaosWheeledVehicleMovementComponent;
class UDDVehicleAccessComponent;
class UDDVehicleTrunkComponent;
class UInputAction;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UPointLightComponent;
class USoundBase;
class USpotLightComponent;
class USpringArmComponent;
class UStaticMesh;
class UStaticMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDDOnVehicleEngineStateChangedSignature, bool, bIsEngineRunning);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDDOnVehicleStealthSignatureChangedSignature, float, NoiseSignature, float, EMSignature);

/**
 * Beschreibt ein einzelnes Rad samt lokaler Position am Fahrzeug fuer Physik und 1:1-Greybox-Visualisierung.
 */
USTRUCT(BlueprintType)
struct DONBAS_DRIFT_API FDDVehicleWheelDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wheel")
	TSubclassOf<UChaosVehicleWheel> WheelClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wheel")
	FName BoneName = NAME_None;

	/** Lokale Radachsen-Offset-Position in cm (X = vorne/hinten, Y = links/rechts). Z wird automatisch aus Bodenfreiheit & Radradius berechnet, sofern bAutoComputeVerticalOffset aktiv ist. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wheel")
	FVector LocalOffsetCm = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wheel")
	bool bIsSteeredFront = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wheel")
	bool bHasHandbrake = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wheel")
	bool bAutoComputeVerticalOffset = true;
};

/**
 * Gemeinsame C++20 Chaos-Vehicles-Basisklasse fuer alle fahrbaren Bodenfahrzeuge (M1-04).
 * Beinhaltet datengetriebenes Fahrverhalten (DT_VehicleConfig), Spritverbrauch, Motor an/aus ([M])
 * inkl. Geraeusch- & EM-Signatur-Reduktion (fuer M1-05 FPV-Drohnen), Scheinwerfer ([L]),
 * Kofferraum-Inventar (UDDVehicleTrunkComponent) und Tuer-Interaktion (UDDVehicleAccessComponent).
 */
UCLASS()
class DONBAS_DRIFT_API ADDVehicleBase : public AWheeledVehiclePawn, public IDDInteractableInterface
{
	GENERATED_BODY()

public:
	ADDVehicleBase(const FObjectInitializer& ObjectInitializer);

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void UnPossessed() override;

	// --- IDDInteractableInterface ---
	virtual bool CanInteract_Implementation(const ADDCharacter* InteractingCharacter) const override;
	virtual FText GetInteractionPromptText_Implementation(const ADDCharacter* InteractingCharacter) const override;
	virtual bool Interact_Implementation(ADDCharacter* InteractingCharacter) override;

	// --- Motor, Sprit & Licht ---

	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Vehicle")
	void ToggleEngine();

	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Vehicle")
	bool SetEngineRunning(bool bShouldRun);

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle")
	bool IsEngineRunning() const { return bEngineRunning; }

	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Vehicle")
	void ToggleHeadlights();

	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Vehicle")
	void SetHeadlightsEnabled(bool bEnabled);

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle")
	bool AreHeadlightsOn() const { return bHeadlightsOn; }

	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Vehicle|Fuel")
	void SetCurrentFuelLiters(float NewFuelLiters);

	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Vehicle|Fuel")
	void RefuelToFull();

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle|Fuel")
	float GetCurrentFuelLiters() const { return CurrentFuelLiters; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle|Fuel")
	float GetFuelCapacityLiters() const { return ActiveConfig.FuelCapacityLiters; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle|Fuel")
	float GetFuelPercent() const;

	// --- Stealth-Schnittstelle fuer M1-05 FPV-Drohnen & M3-02/M3-03 HUD ---

	/** Aktuelle akustische Signatur (0.0 = lautlos stehend mit Motor AUS, bis ~1.0+ bei LKW-Volllast). */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle|Stealth")
	float GetCurrentNoiseSignature() const { return CurrentNoiseSignature; }

	/** Aktuelle elektromagnetische Signatur der Bordelektronik (sinkt drastisch bei Motor AUS & Licht AUS). */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle|Stealth")
	float GetCurrentEMSignature() const { return CurrentEMSignature; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle")
	float GetForwardSpeedKmh() const;

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle")
	bool IsInMud() const { return bIsCurrentlyInMud; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle")
	FText GetLocalizedVehicleName() const;

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle")
	UDDChaosWheeledVehicleMovementComponent* GetDDVehicleMovement() const;

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle")
	UDDVehicleAccessComponent* GetVehicleAccessComponent() const { return VehicleAccessComponent; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Vehicle")
	UDDVehicleTrunkComponent* GetVehicleTrunkComponent() const { return VehicleTrunkComponent; }

	/** Berechnet die erforderliche Spawn-Z-Koordinate des Fahrzeug-Roots fuer eine gegebene Bodenhoehe. */
	float GetSpawnRootHeightAboveGroundCm() const;

	UPROPERTY(BlueprintAssignable, Category = "Donbass Drift|Vehicle")
	FDDOnVehicleEngineStateChangedSignature OnVehicleEngineStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "Donbass Drift|Vehicle|Stealth")
	FDDOnVehicleStealthSignatureChangedSignature OnVehicleStealthSignatureChanged;

protected:
	/** Entfernt zuvor erzeugte prozedurale Greybox-Karosseriekomponenten vor einem Rebuild. */
	void ClearGreyboxBodyVisuals();

	/** Baut die fahrzeugspezifischen 1:1-Greybox-Karosserieteile auf (in Subklassen ueberschrieben). */
	virtual void BuildGreyboxBodyVisuals();

	/** Liefert das Standard-Drehmoment-Profil (true = grossvolumiger LKW-Diesel, false = Benzin-Allrad). */
	virtual bool UsesHeavyDieselTorqueCurve() const { return false; }

	/** Hilfsfunktion fuer Subklassen zum Erzeugen skalierter Greybox-Karosseriebloecke relativ zur Fahrzeug-Unterkante. */
	UStaticMeshComponent* AddGreyboxBodyPart(
		FName ComponentName,
		const FVector& LocalCenterAboveGroundCm,
		const FVector& SizeCm,
		UMaterialInterface* Material,
		const FRotator& LocalRotation = FRotator::ZeroRotator
	);

	void LoadAndApplyVehicleConfig();
	void RebuildWheelVisualComponents();
	void RebuildLightVisualComponents();
	void RefreshLightVisualState();
	void UpdateVisualWheels();
	void UpdateFuelAndEngine(float DeltaSeconds);
	void UpdateMudInteraction(float DeltaSeconds);
	void UpdateStealthSignatures();
	void UpdateEngineAudio();

	// --- Komponenten ---

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> ChassisCollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> VisualBodyRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USpringArmComponent> VehicleCameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraComponent> VehicleFollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USpotLightComponent> HeadlightLeft;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USpotLightComponent> HeadlightRight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPointLightComponent> TaillightLeft;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPointLightComponent> TaillightRight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UAudioComponent> EngineAudioComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UDDVehicleAccessComponent> VehicleAccessComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UDDVehicleTrunkComponent> VehicleTrunkComponent;

	// --- DataTable & Konfiguration ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Config")
	TObjectPtr<UDataTable> VehicleConfigTable;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Config")
	FName VehicleConfigRowName = FName(TEXT("Buchanka_UAZ452"));

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Config")
	EDDVehicleArchetype VehicleArchetype = EDDVehicleArchetype::Buchanka_4x4;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Config")
	FDDVehicleConfigRow ActiveConfig;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Wheels")
	TArray<FDDVehicleWheelDefinition> WheelDefinitions;

	/** Startet den Motor automatisch, wenn der Spieler in ein geparktes Fahrzeug mit Sprit einsteigt. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Engine")
	bool bAutoStartEngineOnPlayerPossess = true;

	/** Optionaler Loop-Sound fuer das Motorgeraeusch (Pitch & Lautstaerke folgen der Drehzahl). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Audio")
	TObjectPtr<USoundBase> EngineLoopSound;

	/** Lokale Scheinwerfer-Positionen (relativ zum Chassis-Zentrum, X = Front, +-Y = Breite, Z = Hoehe). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Lights")
	FVector HeadlightLocalOffsetLeftCm = FVector(232.0f, -68.0f, -27.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Lights")
	FVector HeadlightLocalOffsetRightCm = FVector(232.0f, 68.0f, -27.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Lights")
	FVector HeadlampLensSizeCm = FVector(6.0f, 22.0f, 20.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Lights")
	float HeadlampLensLocalXCm = 219.5f;

	/** Lokale Ruecklicht-Positionen (relativ zum Chassis-Zentrum, direkt aus der Verfolgerkamera sichtbar). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Lights")
	FVector TaillightLocalOffsetLeftCm = FVector(-226.0f, -78.0f, -31.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Lights")
	FVector TaillightLocalOffsetRightCm = FVector(-226.0f, 78.0f, -31.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Lights")
	FVector TaillightLensSizeCm = FVector(6.0f, 16.0f, 22.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Lights")
	float TaillightLensLocalXCm = -219.5f;

	// --- Enhanced Input Actions ---

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> ThrottleAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> BrakeAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> SteerAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> HandbrakeAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> EngineToggleAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> HeadlightsAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> ExitVehicleAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Donbass Drift|Input")
	TObjectPtr<UInputAction> MouseLookAction;

private:
	void EnsureInputActionsLoaded();
	void HandleThrottleInput(const FInputActionValue& Value);
	void HandleThrottleReleased(const FInputActionValue& Value);
	void HandleBrakeInput(const FInputActionValue& Value);
	void HandleBrakeReleased(const FInputActionValue& Value);
	void HandleSteerInput(const FInputActionValue& Value);
	void HandleSteerReleased(const FInputActionValue& Value);
	void HandleHandbrakePressed(const FInputActionValue& Value);
	void HandleHandbrakeReleased(const FInputActionValue& Value);
	void HandleEngineToggleInput(const FInputActionValue& Value);
	void HandleHeadlightsInput(const FInputActionValue& Value);
	void HandleExitVehicleInput(const FInputActionValue& Value);
	void HandleLookInput(const FInputActionValue& Value);

	UPROPERTY(Transient)
	TArray<TObjectPtr<UStaticMeshComponent>> GeneratedGreyboxParts;

	UPROPERTY(Transient)
	TArray<TObjectPtr<USceneComponent>> WheelHubPivots;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UStaticMeshComponent>> WheelVisualMeshes;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UStaticMeshComponent>> HeadlampLensMeshes;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UStaticMeshComponent>> TaillightLensMeshes;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> HeadlampDynamicMID;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> TaillightDynamicMID;

	float CurrentFuelLiters = 42.0f;
	float RequestedThrottleInput = 0.0f;
	float RequestedBrakeInput = 0.0f;
	float CurrentNoiseSignature = 0.0f;
	float CurrentEMSignature = 0.04f;
	bool bEngineRunning = false;
	bool bHeadlightsOn = false;
	bool bIsCurrentlyInMud = false;
};
