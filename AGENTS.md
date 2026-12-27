---
description: "Projekt-Regeln, Architektur, UE5-Standards und Design-Grenzen für Donbass Drift (Vertical Slice)."
---

# AGENTS.md – Donbass Drift (Unreal Engine 5)

Du arbeitest an **Donbass Drift**, einer Open-World Anti-Kriegs-Satire-Sandbox in **Unreal Engine 5** (Third-Person 3D).

## 1. Verbindliche Quellen im Repository
- **Game Design Document (GDD):** @docs/GDD_Donbass_Drift.md
- **Aktueller Vertical-Slice-Backlog:** @docs/BACKLOG_VERTICAL_SLICE.md
- **Concept-Art-Portfolio & Art-Notizen:** @art/CONCEPT_ART_PORTFOLIO.md *(falls im Ordner `art/` abgelegt)*

Lies gezielt nur die Abschnitte aus diesen Dateien, die für das aktuelle Ticket nötig sind.

## 2. Arbeitsweise in Google Antigravity
1. **Planning-First:** Erstelle bei jedem neuen Feature oder Ticket zuerst einen **Implementation Plan** mit konkreter Dateiliste und Akzeptanzkriterien. Warte auf Freigabe, bevor du größere Umbauten startest.
2. **Kleine, testbare Inkremente:** Implementiere immer genau **ein Ticket** aus `@docs/BACKLOG_VERTICAL_SLICE.md` (z. B. `M1-03`), kompiliere sauber und gib eine kurze manuelle Testanleitung für den Unreal Editor aus.
3. **Keine Scope-Explosion:** Alles außerhalb des Vertical Slice (5 Großzonen, Dammbruch, Boote, Helikopter, 6 Radiosender, TV-Shows) bleibt strikt ausgeklammert, solange wir in M1–M4 sind.
4. **Sicherheit:** Führe niemals destruktive Befehle (`rm -rf`, `git push --force`, `git reset --hard`) ohne ausdrückliche Bestätigung aus. Verändere keine binären `.uasset`- oder `.umap`-Dateien mit Text-Tools – nutze für Editor-Operationen ausschließlich Unreal MCP (falls verbunden) oder gib präzise Blueprint/Editor-Schritte an.

## 3. Technische Architektur-Pflichten (Ab Tag 1!)
- **C++20 Kern + Blueprint-Schicht:** Alle Kernsysteme (Verlegungs-Timer, Bestechung & Gier-Spirale, Fraktions-Ruf, EM-Signatur, Drohnen-KI-Basis, Inventar/Versteck, DataTables) gehören in sauberen **C++**-Klassen (`Source/Donbas_Drift/`). Blueprints dienen nur für Prototyping-Werte, UI-Layouts (UMG), Sound-Cues und visuelle Verknüpfung.
- **Datengetriebenes Balancing:** Keine hartcodierten Preise, Timer, Drohnen-Spawnraten oder EM-Schwellenwerte im Code. Nutze `UDataTable` / `UDataAsset` (importierbar über CSV/JSON in `Content/Data/`).
- **Enhanced Input System:** Nutze ausschließlich UE5 Enhanced Input (`UInputAction`, `UInputMappingContext`), kein veraltetes Legacy-Input.
- **Fahrzeugphysik:** Nutze **Chaos Vehicles** für UAZ-452 „Buchanka“, KamAZ-6×6 / Ural-4320 und den BMP.
- **Upgrade-Pfad B → A (4 Regeln):**
  1. Reale **1:1-Proportionen** und Standard-Humanoid-Skelett (UE5-Mannequin-kompatibel).
  2. Stil **Variante B („Ostblock-Retro-Grit“)** ausschließlich über austauschbare Material-Instanzen und ein Post-Processing-Volume (Korn, Vignette, Kontrast) realisieren.
  3. Umgebung als modulares **4×4-Meter-Kitbashing** aufbauen.
  4. Dialoge nutzen **2D-Porträt-Sprites** (kein 3D-Gesichts-MoCap).
- **Setting Switch-Readiness (Variante 0 ↔ Variante 1):**
  - **Niemals** Orts-, Landes-, Fraktions- oder Sendernamen (`Donbass`, `Donezk`, `Russland`, `Ukraine`, `Pobeda FM`) hart im Code oder in UMG-Widgets eintragen.
  - Alle sichtbaren Texte MÜSSEN über **UE5 String Tables** (`ST_Locations`, `ST_Factions`, `ST_UI`, `ST_Dialogues`) geladen werden, umschaltbar über ein Setting-Profile (`Variant0_Real` vs. `Variant1_GTAMirror`).

## 4. Git & GitHub Konventionen
- **Branch-Namen:** `feat/M1-01-projekt-setup`, `fix/drohnen-audio-attenuation`, `docs/gdd-update`
- **Commit-Messages (Conventional Commits):** `feat(drone): add 3D spatial audio hum and EM detection radius (M1-05)`
- **Issues referenzieren:** In PRs/Commits immer `Closes #<Issue-Nummer>` angeben, wenn ein GitHub Issue abgeschlossen wird.
