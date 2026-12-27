// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "DDCharacterTypes.generated.h"

/**
 * 3-stufiges Verletzungsmodell gemaess GDD Abschnitt 11.1 & Backlog M1-03.
 */
UENUM(BlueprintType)
enum class EDDInjuryState : uint8
{
	Healthy UMETA(DisplayName = "Gesund"),
	LightlyWounded UMETA(DisplayName = "Leicht verletzt (Blutung)"),
	HeavilyWounded_300 UMETA(DisplayName = "Schwer verletzt (300er)")
};

/**
 * Datengetriebene Bewegungs-, Kamera-, Kapsel- und Interaktions-Parameter fuer ADDCharacter
 * (importiert aus Content/Data/Balancing/DT_CharacterMovement.csv).
 */
USTRUCT(BlueprintType)
struct DONBAS_DRIFT_API FDDCharacterMovementRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float BaseWalkSpeedCmPerSec = 350.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float BaseSprintSpeedCmPerSec = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float BaseCrouchSpeedCmPerSec = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Capsule")
	float StandingCapsuleHalfHeightCm = 90.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Capsule")
	float CrouchedCapsuleHalfHeightCm = 58.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Capsule")
	float CapsuleRadiusCm = 38.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	float StandingCameraArmOffsetZCm = 65.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	float CrouchedCameraArmOffsetZCm = 32.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	float CameraArmLengthCm = 340.0f;

	/** Visuelle Z-Skalierung fuer das Mannequin in der Hocke, solange noch kein eigenes Crouch-AnimAsset zugewiesen ist. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crouch")
	float CrouchVisualMeshScaleZ = 0.66f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crouch")
	float CrouchInterpSpeed = 12.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	float InteractionTraceDistanceCm = 250.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	float InteractionSphereRadiusCm = 32.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health")
	float MaxHealth = 100.0f;
};

/**
 * Datengetriebene Balancing-Zeile pro Verletzungszustand
 * (importiert aus Content/Data/Balancing/DT_InjuryConfig.csv).
 */
USTRUCT(BlueprintType)
struct DONBAS_DRIFT_API FDDInjuryStateRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Injury")
	EDDInjuryState InjuryState = EDDInjuryState::Healthy;

	/** Obergrenze des Health-Anteils [0..1], bis zu der dieser Zustand aktiv ist (z. B. 0.35 fuer 300er, 0.70 fuer Leicht verletzt, 1.0 fuer Gesund). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Injury")
	float MaxHealthPercentThreshold = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Injury")
	float WalkSpeedMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Injury")
	float CrouchSpeedMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Injury")
	bool bAllowSprint = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Injury")
	float BleedDamagePerSecond = 0.0f;

	/** Minimaler Health-Anteil [0..1], unter den reiner Blutungsschaden nicht weiter abfaellt. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Injury")
	float BleedHealthFloorPercent = 0.35f;

	/** Schluessel in ST_UI fuer Switch-Ready-Statusanzeigen. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Injury")
	FName StatusStringKey = FName(TEXT("UI_STATE_HEALTHY"));
};
