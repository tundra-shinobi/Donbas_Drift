# Donbass Drift – Vertical Slice Backlog (UE5 · 18 Wochen)

> **Nutzung mit GitHub Issues & Google Antigravity:** Jede Zeile (`M1-01` bis `M4-04`) entspricht exakt **einem GitHub Issue** und **einer fokussierten Antigravity-Aufgabe**. Arbeite die Tickets der Reihe nach im **Planning Mode** ab.

---

## Meilenstein 1: Greybox & „Drive & Survive“ (Woche 1–4)
**Gate-Frage:** *Macht allein das Fahren auf der „Todesstraße“ unter Drohnengefahr spürbar Adrenalin und Spaß?*

### `M1-01` UE5 Projekt-Bootstrap, Ordnerstruktur & Git LFS Setup
- **Labels:** `M1`, `setup`, `architecture`
- **Beschreibung:** UE5 C++ Projekt (`DonbassDrift`) einrichten, Enhanced Input & Chaos Vehicles Plugins aktivieren, C++-Modulstruktur (`Core/`, `Character/`, `Vehicles/`, `AI/`, `Systems/`, `UI/`) anlegen, `.gitignore` + `.gitattributes` (Git LFS) testen.
- **Akzeptanzkriterien:**
  - Projekt kompiliert fehlerfrei in UE5 ohne Warnungen.
  - `git status` ignoriert `Binaries/`, `Intermediate/`, `Saved/`, `DerivedDataCache/`.
  - Basis-String-Tables (`ST_Locations`, `ST_UI`) mit Setting-Switch-Umschalter (`Variant0_Real` / `Variant1_GTAMirror`) existieren.

### `M1-02` 1×1-km Greybox-Map „Der Korridor“ (3 Sektoren)
- **Labels:** `M1`, `level-design`, `greybox`
- **Beschreibung:** Blockout-Level `L_Corridor_Greybox` im exakten 1:1-Maßstab und 4×4m-Raster erstellen: Sektor 1 (Garnisons-Vorposten mit Baracke, Depot, Lazarett-Container, Tor), Sektor 2 (600m-„Todesstraße“, MP-Checkpoint, 5–6 Dorfhäuser, Garage, Keller-Versteck), Sektor 3 (3 Industrieruinen + BMP-Hof + Übergabe-Korridor).
- **Akzeptanzkriterien:**
  - Alle drei Sektoren sind nahtlos zu Fuß und per Fahrzeug befahrbar.
  - Deckungs-Blöcke in Sektor 3 haben saubere Brusthöhe für geducktes Schleichen.
  - Zonen-Trigger-Volumes (`Zone_Garrison`, `Zone_DeathRoad`, `Zone_GreyZone`) sind platziert und über C++ abfragbar.

### `M1-03` Third-Person-Controller (Zu Fuß, Deckung, Verletzungs-Basis) ✅
- **Status:** Abgeschlossen (`feat/M1-03-character-injury-controller`, Issue `#3`)
- **Labels:** `M1`, `gameplay`, `character`
- **Beschreibung:** `ADDCharacter` mit Enhanced Input (Laufen, Sprinten, Ducken, Interagieren `[E]`, Einsteigen/Aussteigen in Fahrzeuge) sowie Basis-Health/Injury-Komponente (`UDDInjuryComponent` mit 3 Zuständen: Gesund, Leicht verletzt/Blutung, Schwer verletzt/„300er“).
- **Akzeptanzkriterien:**
  - [x] Flüssiges Umschalten zwischen Gehen, Sprinten und Ducken (Standard UE5 Mannequin).
  - [x] Verletzungszustand „300er“ deaktiviert Sprint und verlangsamt Bewegung spürbar.
  - [x] Sauberes Ein- und Aussteigen an beliebigen Fahrzeugtüren.

### `M1-04` Fahrzeugphysik (Chaos Vehicles): UAZ „Buchanka“ & KamAZ/Ural-LKW ✅
- **Status:** Abgeschlossen (`feat/M1-04-chaos-vehicles`, Issue `#4`)
- **Labels:** `M1`, `vehicles`, `gameplay`
- **Beschreibung:** Basis-Fahrzeugklasse `ADDVehicleBase` (Chaos Vehicles) mit Spritverbrauch, Motor an/aus (`[M]`), Scheinwerfern, Kofferraum-Inventar und spürbar unterschiedlichem Fahrverhalten für UAZ-452 „Buchanka“ (agil) vs. KamAZ-6×6 / Ural-4320 (schwer, träge).
- **Akzeptanzkriterien:**
  - [x] Beide Fahrzeuge fahren glaubwürdig über unebenes Greybox-Terrain und Schlamm-Zonen.
  - [x] Motor lässt sich abstellen (reduziert Geräusch- & EM-Signatur für Drohnen-Stealth).
  - [x] Einsteigen wechselt Kamera und Input-Mapping-Context sauber.

### `M1-05` Erste FPV-Kamikaze-Drohne (KI, 3D-Surren & Deckungslogik)
- **Labels:** `M1`, `ai`, `audio`, `core-pillar`
- **Beschreibung:** `ADDFPVDrone` patrouilliert in Sektor 2 & 3, erkennt Spieler über Sichtlinie, Motorgeräusch und EM-Signatur, stürzt sich bei Erfassung mit ansteigendem 3D-Surren herab und detoniert (Streifschaden → „300er“, Volltreffer → „Cargo 200“).
- **Akzeptanzkriterien:**
  - Charakteristisches 3D-Spatial-Audio-Surren ist 4–6 Sekunden vor Sichtkontakt klar hörbar.
  - Verstecken unter Dächern/in Gebäuden oder Motor abstellen unterbricht die Zielerfassung glaubwürdig.
  - Schaden und Detonationsradius sind über `DT_DroneConfig` (DataTable) einstellbar.

---

## Meilenstein 2: Der Korruptions-Loop (Woche 5–9)
**Gate-Frage:** *Erzeugen Zeitdruck, Geldnot, Misstrauen und Bestechung ohne Cutscenes echte Spieler-Geschichten?*

### `M2-01` Verlegungs-Timer & Tageszyklus-Subsystem
- **Labels:** `M2`, `systems`, `core-loop`
- **Beschreibung:** `UDDDeploymentSubsystem` verwaltet den verkürzten 3-Tage-Verlegungs-Timer, Tageszeit-Wechsel (Morgenappell → Beschaffung → Abendappell) und den Listenstatus (`AUF NULL`, `BEZAHLT`, `KRANKGESCHRIEBEN`).
- **Akzeptanzkriterien:**
  - Morgenappell zeigt aktuelle Restzeit und Listenplatz auf der vergilbten Einsatzliste.
  - Läuft der Timer auf 0 ohne Freikauf/Krankmeldung, triggert die Strafverlegung in Sektor 3.

### `M2-02` Bestechungs-System & Gier-Spirale (Major & Doktor)
- **Labels:** `M2`, `systems`, `ui`, `economy`
- **Beschreibung:** `UDDBriberyComponent` + datengetriebene Preistabelle (`DT_BriberyConfig`). Major „Der Buchhalter“ streicht Spieler für Bargeld/Wodka von der Liste; „Doktor“ stellt gefälschte Krankmeldung aus. Jede wiederholte Bestechung erhöht den Preis exponentiell (Gier-Spirale).
- **Akzeptanzkriterien:**
  - Bestechung aktualisiert sofort Geld, Inventar, Listen-Stempel (`BEZAHLT`) und Verlegungs-Timer.
  - Zweite/dritte Bestechung derselben Person skaliert spürbar im Preis oder fordert Zusatz-Items.

### `M2-03` Inventar, Kofferraum & Externes Versteck (Kasernen-Diebstahl-Risiko)
- **Labels:** `M2`, `systems`, `inventory`
- **Beschreibung:** Rucksack-Limit (`UDDInventoryComponent`) für Bargeld, Diesel-Kanister, Wodka, Verbandspäckchen, Munition und Werkzeuge. Externes Keller-Versteck im Dorf speichert Loot sicher; wertvoller Loot im Rucksack beim Schlafen in der Kaserne hat eine Diebstahl-Chance durch Kameraden.
- **Akzeptanzkriterien:**
  - Items lassen sich zwischen Rucksack, Fahrzeug-Kofferraum und Keller-Versteck verschieben.
  - Übernachten im Keller-Versteck speichert das Spiel (Standard-Modus) und schützt alle Items.

### `M2-04` Zivilisten-Ruf & Unsichtbares Spitzel-Netzwerk (Dorf Sektor 2)
- **Labels:** `M2`, `systems`, `ai`
- **Beschreibung:** `UDDFactionSubsystem` trackt Ruf bei Zivilisten, Kameraden und Offizieren. Plündern im Dorf senkt Zivilisten-Ruf und erhöht die FPV-Drohnen-Spawnrate in Sektor 2 (Spitzel melden Position). Hilfe/Medizin-Abgabe erhöht Ruf und schaltet Keller-Versteck + MP-Warnungen frei.
- **Akzeptanzkriterien:**
  - Negativer Dorf-Ruf löst messbar häufigere FPV-Anflüge in Sektor 2 aus.
  - Positiver Dorf-Ruf schaltet den Zugang zum sicheren Keller-Versteck frei.

### `M2-05` Zwangs-LKW-Fahrt mit Schmuggel-Abzweig & Fail-Forward („300er“ / „GRUZ 200“)
- **Labels:** `M2`, `missions`, `systems`
- **Beschreibung:** Spielbare Routine-Mission: Nachschub-LKW von Sektor 1 über die Todesstraße liefern – mit optionalem Abzweigen von Diesel-Kanistern für den Schwarzmarkt. Dazu Fail-Forward-Schleife: Bei „300er“-K.O. Aufwachen im Lazarett beim Doktor (Rucksack-Loot weg, Timer vorgerückt, Schulden), bei Volltreffer „GRUZ 200“-Stempel-Screen.
- **Akzeptanzkriterien:**
  - Beide Missions-Ausgänge (ehrlich liefern vs. Ladung abzweigen & Verlust melden) sind spielbar.
  - „300er“-K.O. spawnt Spieler sauber im Feldlazarett ohne Absturz oder Softlock.

---

## Meilenstein 3: Look, Satire & Mini-Heist (Woche 10–14)
**Gate-Frage:** *Trifft die Demo die Balance aus schwarzer Satire, Paranoia und GTA-Sandbox-Gefühl?*

### `M3-01` Variante-B Art-Pass („Ostblock-Retro-Grit“) & Post-Processing
- **Labels:** `M3`, `art`, `tech-art`
- **Beschreibung:** Austausch der Greybox-Module gegen 4×4m Mid-Poly-Module mit rauen Texturen in der 6-Farben-Palette (`#EAD6B5`, `#C02828`, `#4B543B`, `#7A4228`, `#43525D`, `#16181B`) + Post-Processing-Material (dezentes VHS-/Bodycam-Korn, das bei Drohnennähe/REW stärker wird).
- **Akzeptanzkriterien:**
  - 60 FPS auf Mittelklasse-GPU in 1080p.
  - Look entspricht konsistent dem Concept-Art-Portfolio (`Variante B`).

### `M3-02` UI/UX Hybrid: Minimal-HUD, „Piepser“, Stempel-Tisch & 2D-Porträts
- **Labels:** `M3`, `ui`, `art`
- **Beschreibung:** Minimal-HUD (Kompass + physischer „Piepser“-Balken), 2D-Dialogbox mit den 4 freigegebenen Porträts (Protagonist, Major mit Mütze & Brille, Doktor, Dorf-Kontakt) sowie haptische Bestechungs-UI mit rotem Stempel-Feedback.
- **Akzeptanzkriterien:**
  - Keine überladenen Standard-HUD-Balken im Gameplay.
  - „Piepser“ schlägt akustisch und visuell an, sobald eine FPV-Drohne in Funkreichweite kommt.

### `M3-03` Echtzeit-Smartphone („TeleGramm“ & Offline-Karte) + EM-Signatur
- **Labels:** `M3`, `ui`, `systems`, `core-pillar`
- **Beschreibung:** Gesprungene Android-Handy-UI öffnet sich in Echtzeit (Spiel pausiert NICHT!). Zeigt Offline-Karte von „Der Korridor“ und dynamische „TeleGramm“-Nachrichten (z. B. MP-Warnungen bei gutem Ruf). Aktives Handy erhöht `UDDEMSignatureComponent`-Wert und zieht Drohnen an.
- **Akzeptanzkriterien:**
  - Öffnen des Handys in Sektor 2/3 erhöht messbar den EM-Signatur-Wert.
  - Flugmodus schützt vor EM-Ortung, blockiert aber neue Nachrichten.

### `M3-04` Waffen (AK mit Ladehemmung + Doppelflinte), REW-Störsender & Drohnenkäfig
- **Labels:** `M3`, `combat`, `vehicles`
- **Beschreibung:** Verrostete Standard-AK (mit Ladehemmungs-Chance), alte doppelläufige Dorfflinte (effektiv gegen anfliegende FPVs), tragbarer REW-Störsender (Akku + Artillerie-Risiko) sowie das erste „Schrott-Customs“-Upgrade in der Dorf-Garage (Drohnenkäfig auf Buchanka, fängt 1–2 FPV-Treffer ab).
- **Akzeptanzkriterien:**
  - FPV-Drohnen lassen sich mit der Doppelflinte abschießen oder kurzzeitig per REW stören.
  - Montierter Käfig verändert Fahrzeugmasse/Sicht und absorbiert 1–2 FPV-Treffer sichtbar.

### `M3-05` Autoradio (Audio-Twist) & Mini-Tier-1-Heist (BMP-Durchbruch)
- **Labels:** `M3`, `audio`, `missions`, `finale`
- **Beschreibung:** 1 satirischer Radiosender im Fahrzeug (inkl. Werbespot & Rauschen Richtung Grauzone; hohe Lautstärke maskiert Drohnensurren). Plus spielbares Demo-Finale: BMP in Sektor 3 mit gestohlenem Diesel/Batterie flottmachen, Erkennungssignal aktivieren und über den Übergabe-Korridor ausbrechen.
- **Akzeptanzkriterien:**
  - Beide Demo-Enden (3 Tage überleben/freikaufen ODER Mini-BMP-Heist) lösen einen sauberen Auswertungs-/Epilog-Screen aus.

---

## Meilenstein 4: Playtest, Switch-Test & Pitch (Woche 15–18)
**Gate-Frage:** *Besteht die Demo den blinden Playtest und ist sie technisch sauber für die Skalierung?*

### `M4-01` Setting-Switch-Funktionstest (Variante 0 ↔ Variante 1)
- **Labels:** `M4`, `qa`, `switch-readiness`
- **Beschreibung:** Ein-Klick-Umschaltung aller String-Tables und Decal-Layer von `Variant0_Real` auf `Variant1_GTAMirror` testen und sicherstellen, dass nirgends hartcodierte Real-Namen übrig bleiben.

### `M4-02` Externer Playtest (15–20 Tester) & Telemetrie/Balancing
- **Labels:** `M4`, `qa`, `balancing`
- **Beschreibung:** Blinde Playtests durchführen, Bestechungspreise, Gier-Faktor, Drohnen-Spawnraten und EM-Werte in den DataTables nachjustieren.

### `M4-03` Save/Load-Stabilität & Packaging (Windows Build)
- **Labels:** `M4`, `release`, `qa`
- **Beschreibung:** Verpackter Shipping-/Development-Build ohne Crash-Bugs, vollständiger Save/Load-Check (Versteck, Timer, Ruf).

### `M4-04` 90-Sekunden-Trailer & Publisher-Pitch-Build
- **Labels:** `M4`, `marketing`, `pitch`
- **Beschreibung:** Gameplay-Aufnahmen aus dem polierten Vertical Slice schneiden (inkl. optionalem Glitch-Intro) und Pitch-Build auf GitHub Release ablegen.
