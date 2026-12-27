---
trigger: model_decision
description: "Anwenden bei Aufgaben zu UI/UX, Texten, String-Tables, Level-Design, Materialien, Post-Processing, Fahrzeug-Assets oder Setting-Switch (Variante 0 vs. 1)."
---

# Art Direction & Switch-Readiness Regeln (Variante B)

## Verbindliche Farbpalette (Variante B – Ostblock-Retro-Grit)
- Papier-Beige: `#EAD6B5` (Einsatzlisten, Akten, Checklisten)
- Stempel-Rot: `#C02828` (Stempel `AUF NULL`, `BEZAHLT`, `GRUZ 200`, Warnungen)
- Olivgrün: `#4B543B` (Uniformen, Fahrzeuge, Minimal-HUD)
- Rostbraun: `#7A4228` (Wracks, Drohnenkäfige, Schlamm)
- Schieferblau: `#43525D` (Himmel, Beton-Schatten, Nebel)
- Anthrazit: `#16181B` (Dossier-/Menü-Basis)

## Zonen-Regeln (Fehler aus früheren Entwürfen vermeiden!)
- **Zone 5 (Null-Linie / Niemandsland):** KEIN fahrender LKW-Verkehr, KEINE sauberen Grenzzäune. Nur schlammige Erdgräben, gespannte Anti-Drohnen-Netze, Stacheldraht, Krater und zerschossene Baumstümpfe.
- **Zone 2 („Todesstraße“):** Haupt-Logistikfahrzeug ist der breite **KamAZ-6×6** (häufiger als Ural-4320), ergänzt um UAZ „Buchanka“.
- **UI/UX Hybrid:** Minimal-HUD im Alltag (Kompass + physischer „Piepser“-Balken), Echtzeit-Smartphone (pausiert das Spiel NICHT, erhöht EM-Signatur!), haptischer Bestechungstisch mit roten Stempeln.

## Switch-Readiness Mapping (0 ↔ 1)
Jeder Name muss über String-Table-Keys aufgelöst werden:
- `LOC_REGION`: `Donbas` ↔ `Ugolbas`
- `LOC_HUB`: `Donezk` ↔ `Schachtjorsk-Grad`
- `LOC_ROAD`: `Todesstraße` ↔ `Wostok-Trasse`
- `LOC_DELTA`: `Oleschky-Delta` ↔ `Plawni-Delta`
- `LOC_RUINS`: `Bachmut / Awdijiwka` ↔ `Koksowka`
- `FAC_OCCUPIER`: `Russland` ↔ `Severija`
- `FAC_DEFENDER`: `Ukraine` ↔ `Valynien`
