// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Character/DDCharacterTypes.h"
#include "DDInjuryComponent.generated.h"

class UDataTable;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnDDInjuryStateChanged,
	EDDInjuryState,
	PreviousState,
	EDDInjuryState,
	NewState
);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnDDHealthChanged,
	float,
	CurrentHealth,
	float,
	MaxHealth
);

/**
 * Verwaltet Gesundheit, Blutung und die 3 Verletzungszustaende
 * (Gesund, Leicht verletzt/Blutung, Schwer verletzt/"300er") vollstaendig datengetrieben ueber DT_InjuryConfig.
 */
UCLASS(ClassGroup = (DonbassDrift), meta = (BlueprintSpawnableComponent))
class DONBAS_DRIFT_API UDDInjuryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDDInjuryComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Initialisiert die maximale Gesundheit (aus DT_CharacterMovement) und laedt die Zustandsregeln. */
	void InitializeHealthConfig(float InMaxHealth);

	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Injury")
	void ApplyInjuryDamage(float DamageAmount);

	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Injury")
	void Heal(float HealAmount);

	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Injury")
	void HealToFull();

	/** Setzt die Gesundheit direkt in das Band des gewuenschten Verletzungszustands (fuer Tests & Skripting). */
	UFUNCTION(BlueprintCallable, Category = "Donbass Drift|Injury")
	void ForceInjuryState(EDDInjuryState TargetState);

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Injury")
	EDDInjuryState GetCurrentState() const { return CurrentState; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Injury")
	float GetCurrentHealth() const { return CurrentHealth; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Injury")
	float GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Injury")
	float GetHealthPercent() const { return (MaxHealth > KINDA_SMALL_NUMBER) ? (CurrentHealth / MaxHealth) : 0.0f; }

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Injury")
	float GetWalkSpeedMultiplier() const;

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Injury")
	float GetCrouchSpeedMultiplier() const;

	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Injury")
	bool IsSprintAllowed() const;

	/** Liefert die lokalisierte Zustandsbezeichnung aus ST_UI. */
	UFUNCTION(BlueprintPure, Category = "Donbass Drift|Injury")
	FText GetLocalizedStatusText() const;

	UPROPERTY(BlueprintAssignable, Category = "Donbass Drift|Injury")
	FOnDDInjuryStateChanged OnInjuryStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "Donbass Drift|Injury")
	FOnDDHealthChanged OnHealthChanged;

protected:
	/** DataTable mit FDDInjuryStateRow-Eintraegen (Content/Data/Balancing/DT_InjuryConfig). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Donbass Drift|Injury")
	TObjectPtr<UDataTable> InjuryConfigTable;

	/** Relativer Fallback-Pfad unter Content/, falls im Editor kein UDataTable-Asset zugewiesen wurde. */
	UPROPERTY(EditDefaultsOnly, Category = "Donbass Drift|Injury")
	FString FallbackCsvRelativePath = TEXT("Data/Balancing/DT_InjuryConfig.csv");

private:
	void LoadStateRulesFromData();
	void EvaluateInjuryState();
	const FDDInjuryStateRow* FindRuleForState(EDDInjuryState State) const;

	TArray<FDDInjuryStateRow> CachedStateRules;
	float MaxHealth = 100.0f;
	float CurrentHealth = 100.0f;
	EDDInjuryState CurrentState = EDDInjuryState::Healthy;
};
