// Copyright Donbass Drift Team. All Rights Reserved.

#include "Character/DDInjuryComponent.h"
#include "Core/DDTypes.h"
#include "Donbas_Drift.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "Internationalization/Text.h"
#include "Misc/FileHelper.h"
#include "Misc/PackageName.h"
#include "Misc/Paths.h"

#if !UE_BUILD_SHIPPING
namespace
{
	UDDInjuryComponent* FindLocalPlayerInjuryComponent(UWorld* World)
	{
		if (World == nullptr)
		{
			return nullptr;
		}

		if (const APlayerController* PC = World->GetFirstPlayerController())
		{
			if (const APawn* Pawn = PC->GetPawn())
			{
				return Pawn->FindComponentByClass<UDDInjuryComponent>();
			}
		}

		return nullptr;
	}

	void LogInjuryStatusToScreen(const UDDInjuryComponent* InjuryComp)
	{
		if (InjuryComp == nullptr)
		{
			return;
		}

		const FString Msg = FString::Printf(
			TEXT("InjuryState=%s | HP=%.1f/%.1f | WalkMult=%.2f | SprintAllowed=%s"),
			*InjuryComp->GetLocalizedStatusText().ToString(),
			InjuryComp->GetCurrentHealth(),
			InjuryComp->GetMaxHealth(),
			InjuryComp->GetWalkSpeedMultiplier(),
			InjuryComp->IsSprintAllowed() ? TEXT("YES") : TEXT("NO")
		);

		UE_LOG(LogDonbassDrift, Display, TEXT("%s"), *Msg);
		if (GEngine != nullptr)
		{
			GEngine->AddOnScreenDebugMessage(9301, 6.0f, FColor(192, 40, 40), Msg);
		}
	}

	FAutoConsoleCommand GSetInjuryStateCmd(
		TEXT("dd.SetInjuryState"),
		TEXT("Setzt den Verletzungszustand des Spielers: 0 = Gesund, 1 = Leicht verletzt (Blutung), 2 = 300er."),
		FConsoleCommandWithWorldArgsAndOutputDeviceDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World, FOutputDevice& /*Ar*/)
		{
			if (Args.Num() < 1)
			{
				UE_LOG(LogDonbassDrift, Warning, TEXT("Usage: dd.SetInjuryState <0|1|2>"));
				return;
			}

			if (UDDInjuryComponent* InjuryComp = FindLocalPlayerInjuryComponent(World))
			{
				const int32 Raw = FCString::Atoi(*Args[0]);
				EDDInjuryState Target = EDDInjuryState::Healthy;
				if (Raw == 1)
				{
					Target = EDDInjuryState::LightlyWounded;
				}
				else if (Raw >= 2)
				{
					Target = EDDInjuryState::HeavilyWounded_300;
				}

				InjuryComp->ForceInjuryState(Target);
				LogInjuryStatusToScreen(InjuryComp);
			}
		})
	);

	FAutoConsoleCommand GDamagePlayerCmd(
		TEXT("dd.DamagePlayer"),
		TEXT("Fuegt dem Spieler Schaden zu: dd.DamagePlayer <Amount>."),
		FConsoleCommandWithWorldArgsAndOutputDeviceDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World, FOutputDevice& /*Ar*/)
		{
			const float Amount = (Args.Num() > 0) ? FCString::Atof(*Args[0]) : 35.0f;
			if (UDDInjuryComponent* InjuryComp = FindLocalPlayerInjuryComponent(World))
			{
				InjuryComp->ApplyInjuryDamage(Amount);
				LogInjuryStatusToScreen(InjuryComp);
			}
		})
	);

	FAutoConsoleCommand GHealPlayerCmd(
		TEXT("dd.HealPlayer"),
		TEXT("Heilt den Spieler vollstaendig auf Zustand Gesund."),
		FConsoleCommandWithWorldDelegate::CreateLambda([](UWorld* World)
		{
			if (UDDInjuryComponent* InjuryComp = FindLocalPlayerInjuryComponent(World))
			{
				InjuryComp->HealToFull();
				LogInjuryStatusToScreen(InjuryComp);
			}
		})
	);
}
#endif // !UE_BUILD_SHIPPING

UDDInjuryComponent::UDDInjuryComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.2f;
}

void UDDInjuryComponent::BeginPlay()
{
	if (InjuryConfigTable == nullptr && FPackageName::DoesPackageExist(TEXT("/Game/Data/Balancing/DT_InjuryConfig")))
	{
		InjuryConfigTable = LoadObject<UDataTable>(nullptr, TEXT("/Game/Data/Balancing/DT_InjuryConfig.DT_InjuryConfig"));
	}

	Super::BeginPlay();
	LoadStateRulesFromData();
	EvaluateInjuryState();
}

void UDDInjuryComponent::TickComponent(
	const float DeltaTime,
	const ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	const FDDInjuryStateRow* ActiveRule = FindRuleForState(CurrentState);
	if (ActiveRule == nullptr || ActiveRule->BleedDamagePerSecond <= 0.0f)
	{
		return;
	}

	const float BleedFloorHp = FMath::Clamp(ActiveRule->BleedHealthFloorPercent, 0.0f, 1.0f) * MaxHealth;
	if (CurrentHealth > BleedFloorHp)
	{
		const float NewHealth = FMath::Max(BleedFloorHp, CurrentHealth - ActiveRule->BleedDamagePerSecond * DeltaTime);
		if (!FMath::IsNearlyEqual(NewHealth, CurrentHealth))
		{
			CurrentHealth = NewHealth;
			OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
			EvaluateInjuryState();
		}
	}
}

void UDDInjuryComponent::InitializeHealthConfig(const float InMaxHealth)
{
	if (InMaxHealth > 1.0f)
	{
		MaxHealth = InMaxHealth;
		CurrentHealth = MaxHealth;
	}

	LoadStateRulesFromData();
	EvaluateInjuryState();
}

void UDDInjuryComponent::ApplyInjuryDamage(const float DamageAmount)
{
	if (DamageAmount <= 0.0f)
	{
		return;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth - DamageAmount, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
	EvaluateInjuryState();
}

void UDDInjuryComponent::Heal(const float HealAmount)
{
	if (HealAmount <= 0.0f)
	{
		return;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
	EvaluateInjuryState();
}

void UDDInjuryComponent::HealToFull()
{
	CurrentHealth = MaxHealth;
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
	EvaluateInjuryState();
}

void UDDInjuryComponent::ForceInjuryState(const EDDInjuryState TargetState)
{
	if (CachedStateRules.IsEmpty())
	{
		LoadStateRulesFromData();
	}

	float TargetPercent = 1.0f;
	float LowerBandPercent = 0.0f;

	for (const FDDInjuryStateRow& Rule : CachedStateRules)
	{
		if (Rule.InjuryState == TargetState)
		{
			TargetPercent = (TargetState == EDDInjuryState::Healthy)
				? Rule.MaxHealthPercentThreshold
				: 0.5f * (LowerBandPercent + Rule.MaxHealthPercentThreshold);
			break;
		}
		LowerBandPercent = Rule.MaxHealthPercentThreshold;
	}

	CurrentHealth = FMath::Clamp(TargetPercent * MaxHealth, 1.0f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
	EvaluateInjuryState();
}

float UDDInjuryComponent::GetWalkSpeedMultiplier() const
{
	if (const FDDInjuryStateRow* Rule = FindRuleForState(CurrentState))
	{
		return Rule->WalkSpeedMultiplier;
	}
	return 1.0f;
}

float UDDInjuryComponent::GetCrouchSpeedMultiplier() const
{
	if (const FDDInjuryStateRow* Rule = FindRuleForState(CurrentState))
	{
		return Rule->CrouchSpeedMultiplier;
	}
	return 1.0f;
}

bool UDDInjuryComponent::IsSprintAllowed() const
{
	if (const FDDInjuryStateRow* Rule = FindRuleForState(CurrentState))
	{
		return Rule->bAllowSprint;
	}
	return CurrentState != EDDInjuryState::HeavilyWounded_300;
}

FText UDDInjuryComponent::GetLocalizedStatusText() const
{
	FName Key(TEXT("UI_STATE_HEALTHY"));
	if (const FDDInjuryStateRow* Rule = FindRuleForState(CurrentState))
	{
		Key = Rule->StatusStringKey;
	}

	return FText::FromStringTable(DDStringTables::UI(), Key.ToString());
}

void UDDInjuryComponent::LoadStateRulesFromData()
{
	CachedStateRules.Reset();

	auto ExtractRows = [&](const UDataTable* Table)
	{
		if (Table == nullptr)
		{
			return;
		}

		TArray<FDDInjuryStateRow*> Rows;
		Table->GetAllRows<FDDInjuryStateRow>(TEXT("UDDInjuryComponent::LoadStateRulesFromData"), Rows);
		for (const FDDInjuryStateRow* Row : Rows)
		{
			if (Row != nullptr)
			{
				CachedStateRules.Add(*Row);
			}
		}
	};

	if (InjuryConfigTable != nullptr)
	{
		ExtractRows(InjuryConfigTable);
	}

	if (CachedStateRules.IsEmpty())
	{
		const FString CsvPath = FPaths::Combine(FPaths::ProjectContentDir(), FallbackCsvRelativePath);
		FString CsvContent;
		if (FFileHelper::LoadFileToString(CsvContent, *CsvPath))
		{
			UDataTable* TempTable = NewObject<UDataTable>(GetTransientPackage());
			TempTable->RowStruct = FDDInjuryStateRow::StaticStruct();
			const TArray<FString> ImportProblems = TempTable->CreateTableFromCSVString(CsvContent);
			for (const FString& Problem : ImportProblems)
			{
				UE_LOG(LogDonbassDrift, Warning, TEXT("DT_InjuryConfig CSV warning: %s"), *Problem);
			}
			ExtractRows(TempTable);
		}
	}

	// Aufsteigend nach MaxHealthPercentThreshold sortieren (z. B. 0.35 -> 300er, 0.70 -> Leicht verletzt, 1.00 -> Gesund)
	CachedStateRules.Sort([](const FDDInjuryStateRow& A, const FDDInjuryStateRow& B)
	{
		return A.MaxHealthPercentThreshold < B.MaxHealthPercentThreshold;
	});
}

void UDDInjuryComponent::EvaluateInjuryState()
{
	if (CachedStateRules.IsEmpty())
	{
		return;
	}

	const float HealthPct = GetHealthPercent();
	EDDInjuryState ResolvedState = CachedStateRules.Last().InjuryState;

	for (const FDDInjuryStateRow& Rule : CachedStateRules)
	{
		if (HealthPct <= Rule.MaxHealthPercentThreshold + KINDA_SMALL_NUMBER)
		{
			ResolvedState = Rule.InjuryState;
			break;
		}
	}

	if (ResolvedState != CurrentState)
	{
		const EDDInjuryState OldState = CurrentState;
		CurrentState = ResolvedState;
		OnInjuryStateChanged.Broadcast(OldState, CurrentState);
	}
}

const FDDInjuryStateRow* UDDInjuryComponent::FindRuleForState(const EDDInjuryState State) const
{
	for (const FDDInjuryStateRow& Rule : CachedStateRules)
	{
		if (Rule.InjuryState == State)
		{
			return &Rule;
		}
	}
	return nullptr;
}
