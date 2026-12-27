#!/usr/bin/env bash
# Erstellt automatisch Labels, Milestone 1 und die ersten 5 Issues auf GitHub.
# Voraussetzung: GitHub CLI (gh) installiert & eingeloggt (gh auth login) im Repo-Ordner.

set -e

echo "Erstelle Labels..."
for label in "M1" "M2" "M3" "M4" "setup" "architecture" "level-design" "greybox" "gameplay" "character" "vehicles" "ai" "audio" "core-pillar" "systems" "ui"; do
  gh label create "$label" --force 2>/dev/null || true
done

echo "Erstelle Meilenstein 1 Issues..."
gh issue create --title "[M1-01] UE5 Projekt-Bootstrap, Ordnerstruktur & Git LFS Setup" --label "M1,setup,architecture" --body "Siehe docs/BACKLOG_VERTICAL_SLICE.md (M1-01). UE5 C++20 Struktur, Enhanced Input, Chaos Vehicles, String-Table Switch-Readiness & Git LFS verifizieren."
gh issue create --title "[M1-02] 1x1-km Greybox-Map 'Der Korridor' (3 Sektoren)" --label "M1,level-design,greybox" --body "Siehe docs/BACKLOG_VERTICAL_SLICE.md (M1-02). Blockout im 1:1-Maßstab & 4x4m-Raster: Garnisons-Vorposten, 600m-Todesstraße + Dorf, Grauzone-Industrieruine + BMP-Hof."
gh issue create --title "[M1-03] Third-Person-Controller (Zu Fuß, Deckung, 300er-Injury-Basis)" --label "M1,gameplay,character" --body "Siehe docs/BACKLOG_VERTICAL_SLICE.md (M1-03). ADDCharacter mit Enhanced Input, Ducken, Interaktion und UDDInjuryComponent (Gesund / Leicht / 300er)."
gh issue create --title "[M1-04] Fahrzeugphysik (Chaos Vehicles): Buchanka & KamAZ/Ural" --label "M1,vehicles,gameplay" --body "Siehe docs/BACKLOG_VERTICAL_SLICE.md (M1-04). ADDVehicleBase mit Sprit, Motor an/aus (EM/Audio-Stealth), Kofferraum-Inventar, UAZ Buchanka & KamAZ-6x6."
gh issue create --title "[M1-05] Erste FPV-Kamikaze-Drohne (KI, 3D-Surren & Deckungslogik)" --label "M1,ai,audio,core-pillar" --body "Siehe docs/BACKLOG_VERTICAL_SLICE.md (M1-05). ADDFPVDrone mit 3D-Surren (4-6s Vorwarnung), Sicht/Audio/EM-Sensorik, Deckungslogik und DataTable-Config."

echo "Fertig! Alle 5 Issues für Meilenstein 1 wurden auf GitHub angelegt."
