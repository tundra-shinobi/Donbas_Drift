---
trigger: glob
globs: "*.h, *.cpp, *.Build.cs, *.Target.cs"
description: "Unreal Engine 5 C++20 Coding Standards, Naming Conventions, UPROPERTY/UFUNCTION Regeln und Architektur-Grenzen für Donbass Drift."
---

# UE5 C++ Coding Standards – Donbass Drift

## Naming & Struktur
- Standard Unreal Prefixe einhalten: `A` (Actor), `U` (UObject/Component), `F` (Struct), `E` (Enum), `I` (Interface).
- Projekt-Prefix `DD` für zentrale Gameplay-Klassen verwenden, z. B. `ADDCharacter`, `UDDBriberyComponent`, `UDDEMSignatureComponent`, `ADDDroneBase`, `UDDDeploymentSubsystem`.
- Ordnerstruktur unter `Source/DonbassDrift/`:
  - `Core/` (GameMode, GameInstance, Subsystems, SaveGame, Setting-Switch-Config)
  - `Character/` (Player, Health/300er-Injury-Component, Inventory/Stash)
  - `Vehicles/` (Chaos-Vehicle-Basis, Buchanka, KamAZ/Ural, ScrapCustoms-Component)
  - `AI/` (FPV- & Aufklärungsdrohnen, EM-Sensorik, MP-Wachen, Dorf-Spitzel)
  - `Systems/` (DeploymentTimer, Bribery & Gier-Spirale, FactionReputation, HeistState)
  - `UI/` (HUD, Smartphone/TeleGramm, Stempel-Einsatzliste, 2D-Porträt-Dialoge)

## Best Practices
- **Keine Logik in Tick(), wenn Timer/Events reichen:** Für Verlegungs-Timer, EM-Signatur-Checks und Drohnen-Scans `FTimerManager` oder Delegate-Events (`DECLARE_DYNAMIC_MULTICAST_DELEGATE`) nutzen.
- **Blueprint-Exposition:** Relevante Parameter für Designer über `UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="DonbassDrift|...")` freigeben.
- **Lokalisierung & Switch-Readiness:** Für alle UI-Texte `FText` und `LOCTABLE(...)` verwenden – niemals hartcodierte `FString`-Ortsnamen für Spieler-UI.
- **Subsystems bevorzugen:** Globale Systeme (Verlegungs-Timer, Fraktions-Ruf, Setting-Switch, Save/Load) als `UGameInstanceSubsystem` oder `UWorldSubsystem` statt überladener GameMode-Klassen bauen.
- **Header-Hygiene:** Forward Declarations in `.h`-Dateien bevorzugen; Includes erst in `.cpp`.
