// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DDInteractableInterface.generated.h"

class ADDCharacter;

UINTERFACE(MinimalAPI, Blueprintable)
class UDDInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Einheitliche C++20- und Blueprint-Schnittstelle fuer [E]-Interaktionen
 * (Fahrzeugtueren, Einsatzliste, Bestechungstisch, Verstecke).
 */
class DONBAS_DRIFT_API IDDInteractableInterface
{
	GENERATED_BODY()

public:
	/** Prueft, ob der gegebene Charakter aktuell mit diesem Objekt interagieren kann. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Donbass Drift|Interaction")
	bool CanInteract(const ADDCharacter* InteractingCharacter) const;

	/** Liefert den lokalisierten Prompt-Text aus ST_UI (z. B. "[E] Einsteigen"). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Donbass Drift|Interaction")
	FText GetInteractionPromptText(const ADDCharacter* InteractingCharacter) const;

	/** Fuehrt die Interaktion aus und gibt bei Erfolg true zurueck. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Donbass Drift|Interaction")
	bool Interact(ADDCharacter* InteractingCharacter);
};
