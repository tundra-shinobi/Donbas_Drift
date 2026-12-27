# Google Antigravity – Steuerungs- & Prompt-Vorlagen für Donbass Drift

> **Wichtige Grundregel:** Starte komplexe Aufgaben in Antigravity immer im **Planning Mode** (nicht Fast Mode). Prüfe zuerst den generierten *Implementation Plan* und die *Task List*, bevor du die Ausführung freigibst.

---

## Prompt 1: Projekt-Kickoff & Architektur-Setup (Ticket `M1-01`)

```text
Wir starten die Entwicklung von "Donbass Drift" in Unreal Engine 5.
Lies zuerst @AGENTS.md sowie die Abschnitte 12, 13 und 14 aus @docs/GDD_Donbass_Drift.md und das Ticket M1-01 aus @docs/BACKLOG_VERTICAL_SLICE.md.

Arbeite strikt im PLANNING MODE:
1. Analysiere das bestehende UE5-Projektverzeichnis im Workspace (Engine-Version, Plugins, Source-Ordner).
2. Erstelle einen Implementation Plan und eine Task List ausschließlich für Ticket M1-01:
   - C++20-Modul- und Ordnerstruktur unter Source/DonbassDrift/ (Core, Character, Vehicles, AI, Systems, UI)
   - Aktivierung von Enhanced Input und Chaos Vehicles
   - Basis-Subsystem für Switch-Readiness (UDDSettingProfileSubsystem + String-Tables ST_Locations, ST_Factions, ST_UI mit Umschaltung Variant0_Real <-> Variant1_GTAMirror)
   - Prüfung von .gitignore und .gitattributes (Git LFS) für GitHub
3. Nenne offene Fragen oder fehlende Voraussetzungen im Plan.
4. STOPPE nach dem Implementation Plan und ändere noch keine Dateien, bis ich den Plan freigegeben habe.
```

---

## Prompt 2: Standard-Prompt für jedes weitere Ticket (z. B. `M1-03`, `M1-04`, `M1-05`)

```text
Bearbeite Ticket [TICKET-ID, z. B. M1-05] aus @docs/BACKLOG_VERTICAL_SLICE.md.
Beachte alle Regeln aus @AGENTS.md sowie die relevante Systembeschreibung in @docs/GDD_Donbass_Drift.md.

Vorgehen (PLANNING MODE):
1. Erstelle zuerst einen kompakten Implementation Plan mit:
   - exakter Liste der neuen/geänderten C++-Dateien (.h/.cpp) und DataTables
   - welche Teile in C++ und welche minimal im Unreal Editor / Blueprint eingerichtet werden müssen
   - konkreten Testschritten zur Prüfung der Akzeptanzkriterien aus dem Ticket
2. Keine Scope-Erweiterungen außerhalb des Tickets! Alle Balancing-Werte gehören in DataTables/UPROPERTY statt Hardcoding.
3. Warte auf mein OK für den Plan, bevor du Code schreibst.
```

---

## Prompt 3: Unreal MCP – Level-Greybox & Editor-Aktionen (Ticket `M1-02`, ab UE 5.8 / mit Unreal MCP)

```text
Nutze den verbundenen Unreal MCP Server, um im Level L_Corridor_Greybox den Blockout für Sektor 1 (Garnisons-Vorposten) aus Ticket M1-02 (@docs/BACKLOG_VERTICAL_SLICE.md) anzulegen.
Halte strikt das 4x4m-Raster und reale 1:1-Proportionen ein (siehe @AGENTS.md):
- Umzäunter Hof (ca. 60x50m) mit bewachtem Tor
- Baracke (2-stöckig) mit Platzhalter-Aushangbrett für die Einsatzliste
- Überdachtes Treibstoff-Depot links
- Feldlazarett-Container rechts
- Trigger-Volume "Zone_Garrison" über dem gesamten Bereich

Erstelle zuerst einen kurzen Raumplan mit Koordinaten im Planning Mode und warte auf meine Freigabe, bevor du Aktoren im Editor platzierst.
```

---

## Prompt 4: Session fortsetzen („Wo waren wir?“)

```text
Prüfe git status, die letzten 5 git commits und @docs/BACKLOG_VERTICAL_SLICE.md.
Fasse in 5 kurzen Bulletpoints zusammen:
1. Welches Ticket zuletzt abgeschlossen wurde
2. Ob es uncommittete Änderungen oder Compiler-Fehler gibt
3. Was das nächste offene Ticket ist – und schlage direkt den Implementation Plan dafür vor.
```

---

## Prompt 5: Sauberer GitHub-Abschluss pro Ticket

```text
Führe für das abgeschlossene Ticket [TICKET-ID] folgende Schritte aus:
1. Prüfe den Code auf Einhaltung von @AGENTS.md (keine hartcodierten Ortsnamen, keine vergessenen Debug-Logs, sauberer Build).
2. Aktualisiere den Status von [TICKET-ID] in @docs/BACKLOG_VERTICAL_SLICE.md.
3. Schlage eine Conventional-Commit-Nachricht inkl. "Closes #<Issue-Nr>" und eine kurze PR-Beschreibung vor.
Führe git push erst nach meiner ausdrücklichen Freigabe aus.
```
