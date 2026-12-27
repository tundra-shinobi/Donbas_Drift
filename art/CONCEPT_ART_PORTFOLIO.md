# DONBASS DRIFT – Concept Art Portfolio & Art Handoff Guide (v1.0)

> **Verwendungszweck:** Verbindliches visuelles Referenzpaket für 2D-/3D-Artists, UI/UX-Designer, Level-Designer und Gameplay-Entwickler. Enthält ausschließlich die **24 freigegebenen Concept-Art-Assets** (alle verworfenen Zwischenstände wurden bereinigt) inklusive konkreter Produktions-, Korrektur- und System-Notizen.

---

## Projekt-Steckbrief & Visuelle Leitplanken

| Parameter | Festlegung |
| :--- | :--- |
| **Arbeitstitel** | **Donbass Drift** *(Switch-Option vor Release: Ugolbas Drift / Cargo 500 / K.O.N.T.R.A.K.T.N.I.K.)* |
| **Genre & Ton** | Open-World Anti-Kriegs-Satire-Sandbox (*GTA* × *Escape from Tarkov* × *Kenshi* × *Catch-22*) |
| **Start- & Prototyp-Grafikstil** | **Variante B: „Ostblock-Retro-Grit“** (Stilisiertes Mid-Poly-3D, raue malerische Texturen, VHS-/Bodycam-Korn, 2D-Dialogporträts, Bürokratie-/Stempel-UI) |
| **Optionales Upgrade-Ziel** | **Variante A: „Dreckiger Ostblock-Realismus“** (Semi-realistischer AA-Look bei entsprechendem Budget/Funding – ohne Umbau von Code oder Level-Layout) |
| **Setting-Strategie** | **Variante 0 (Realer Donbas)** für Prototyp & Vertical Slice mit technischer **Switch-Readiness** für **Variante 1 („GTA-Spiegel“: Severija / Valynien / Ugolbas)** |
| **Enthaltene Assets** | **24 freigegebene Konzeptgrafiken** in 6 Ordnern (`images/01_...` bis `images/06_...`) + Offline-Browser-Vorschau (`PORTFOLIO_PREVIEW.html`) |

### Verbindliche Farbpalette – Variante B (Startstil)

| Farbe | Hex-Code | Verwendung im Spiel |
| :--- | :--- | :--- |
| **Papier-Beige** | `#EAD6B5` | Einsatzlisten, Akten, Namensschilder, Checklisten, Plakate |
| **Stempel-Rot** | `#C02828` | Bürokratie-Stempel (`AUF NULL`, `BEZAHLT`, `GRUZ 200`), Logo-Typo, Heist-Fäden, Alarm-Peaks |
| **Olivgrün** | `#4B543B` | Uniformen, Militärfahrzeuge (Buchanka, KamAZ, Ural, BMP), HUD-Rahmen |
| **Rostbraun** | `#7A4228` | Wracks, Wellblech, Drohnenkäfige, Schlamm, verrottetes Metall |
| **Schieferblau** | `#43525D` | Bewölkter Himmel, Beton-Schatten, Nebel, kaltes Nachtlicht |
| **Anthrazit** | `#16181B` | Dossier-/Menü-Hintergründe, dunkle Innenräume, Nacht-Asphalt |

> **Zonen-Akzentfarben (Orientierung ohne Minimap):** Zone 1 Nacht-Clubs = billiges Neon-Pink (`#E43B8F`) & Warmgelb; Zone 3 Überflutetes Delta = trübes Schilf-/Wassergrün; Zone 4 Ruinenstadt = monochromes Aschgrau & Ruß; Zone 5 Null-Linie = dunkler Schlamm & blasser Bodennebel.

---

## Verbindliche Produktionsregeln ab Tag 1 (Für Entwickler & Technical Artists)

### A. Die 4 Regeln für den sauberen Grafik-Upgrade-Pfad (B → A)
1. **Reale 1:1-Proportionen & Standard-Humanoid-Rigs:** Keine überzeichneten Comic-Maße bei Gebäuden, Fahrzeugen oder Figuren. Alle Charaktere nutzen ein standardisiertes Skelett (z. B. UE5-Mannequin), sodass High-Poly-Modelle später alle Animationen und Kollisionen 1:1 übernehmen.
2. **Moderne PBR-Engine mit Stil-Aufsatz:** Direkt in **Unreal Engine 5** (Empfehlung bei angestrebtem B→A-Upgrade) oder **Unity URP** bauen. Der Retro-Grit-Look entsteht über austauschbare Material-Instanzen und ein Post-Processing-Profil (Korn, Vignette, Schattenkontrast) statt über eine Sackgassen-Retro-Pipeline.
3. **Modulares 4×4-Meter-Kitbashing:** Plattenbauten, Dorfhäuser, Zäune, Sandsack-Stellungen und Industrieruinen basieren auf festen Raster-Modulen – ein Asset-Austausch aktualisiert ganze Straßenzüge ohne Leveldesign-Umbau.
4. **2D-Dialogporträts als dauerhafte Kostenbremse:** Auch bei einem späteren Grafik-Upgrade auf Variante A bleiben die ausdrucksstarken 2D-Dialogporträts und die Bürokratie-Stempel-UI erhalten (spart teures Gesichts-Motion-Capturing).

### B. Technische „Switch-Readiness“ (Real-Setting 0 ↔ GTA-Spiegel 1)
1. **Zentrale String-Tables:** Orts-, Länder-, Fraktions-, Sender- und Eigennamen niemals fest in Dialoge, Shader oder UI-Grafiken einbrennen (*Donezk ↔ Schachtjorsk-Grad*, *Russland ↔ Severija*, *Ukraine ↔ Valynien*, *Donbas ↔ Ugolbas*).
2. **Getrennte Decal- & Textur-Layer:** Flaggen, Ortsschilder, Fahrzeugmarkierungen, Uniform-Patches (z. B. Taktik-Wanja), Billboards und TV-Logos auf separaten Layern ablegen, damit ein Batch-Austausch vor dem Release möglich ist.
3. **Voice-Acting-Timing:** Vollständige Sprachaufnahmen erst nach der finalen Go/No-Go-Entscheidung zwischen Variante 0 und Variante 1 produzieren.

---

## Schnellübersicht (Asset-Index)

| Nr. | Datei | Kategorie | Status | Scope |
| :---: | :--- | :--- | :--- | :--- |
| 01 | [`01_Moodboard_Variante_B_Ostblock_Retro_Grit_STARTSTIL.jpg`](images/01_Art_Direction_Moodboards/01_Moodboard_Variante_B_Ostblock_Retro_Grit_STARTSTIL.jpg) | 01 Art Direction Moodboards | FREIGEGEBEN · Primärer Produktionsstil (Prototyp & Vertical Slice) | Vertical Slice + Vollproduktion (Basis) |
| 02 | [`02_Moodboard_Variante_A_Ostblock_Realismus_UPGRADE_ZIEL.jpg`](images/01_Art_Direction_Moodboards/02_Moodboard_Variante_A_Ostblock_Realismus_UPGRADE_ZIEL.jpg) | 01 Art Direction Moodboards | FREIGEGEBEN · Optionales Upgrade-Ziel (Pfad B → A) | Erst ab durchfinanzierter Vollproduktion / Publisher-Deal |
| 03 | [`01_Key_Art_Todesstrasse_Buchanka_Drohne.jpg`](images/02_Key_Art/01_Key_Art_Todesstrasse_Buchanka_Drohne.jpg) | 02 Key Art | FREIGEGEBEN · Haupt-Key-Art / Pitch & Steam-Capsule | Pitch-Deck, Storefront, Cover-Referenz |
| 04 | [`02_Key_Art_Ensemble_Poster_Vertical_Slice.jpg`](images/02_Key_Art/02_Key_Art_Ensemble_Poster_Vertical_Slice.jpg) | 02 Key Art | FREIGEGEBEN · Mit kleinem Korrekturhinweis (Tolja-Gesicht) | Pitch-Deck, Pressekit, Ladebildschirm-Referenz |
| 05 | [`01_Dossier_Vertical_Slice_Kernfiguren.jpg`](images/03_Charaktere_2D_Portraets/01_Dossier_Vertical_Slice_Kernfiguren.jpg) | 03 Charaktere 2D Portraets | FREIGEGEBEN · Finale Fassung (v3 – Major mit Mütze & Brille) | Vertical Slice (Must-Have für Meilenstein 3) |
| 06 | [`02_Dossier_Gegenspieler_und_Anker.jpg`](images/03_Charaktere_2D_Portraets/02_Dossier_Gegenspieler_und_Anker.jpg) | 03 Charaktere 2D Portraets | FREIGEGEBEN · Finale Fassung (v2 – überarbeiteter Tolja & Swetlana) | Vollproduktion (Mafia-, Offiziers- & Schwarze-Witwe-Questreihen) |
| 07 | [`03_Dossier_Strangers_and_Freaks.jpg`](images/03_Charaktere_2D_Portraets/03_Dossier_Strangers_and_Freaks.jpg) | 03 Charaktere 2D Portraets | FREIGEGEBEN · Vollständiges Nebenfiguren-Set | Vollproduktion (Sandbox-Nebenquests, Medien & Heist-Komplizen) |
| 08 | [`01_Zone1_Garnisons_Vorposten_Morgenappell.jpg`](images/04_Zonen_und_Gameplay/01_Zone1_Garnisons_Vorposten_Morgenappell.jpg) | 04 Zonen und Gameplay | FREIGEGEBEN · Vertical Slice Startbereich | Vertical Slice (Meilenstein 1–3) |
| 09 | [`02_Zone1_Hinterland_Metropole_Mafia_Club_Nacht.jpg`](images/04_Zonen_und_Gameplay/02_Zone1_Hinterland_Metropole_Mafia_Club_Nacht.jpg) | 04 Zonen und Gameplay | FREIGEGEBEN · Vollproduktion Zone 1 (Stil Donezk) | Vollproduktion (Mafia- & Verwaltungs-Pfad) |
| 10 | [`03_Zone2_Todesstrasse_Dorfrand_Ural.jpg`](images/04_Zonen_und_Gameplay/03_Zone2_Todesstrasse_Dorfrand_Ural.jpg) | 04 Zonen und Gameplay | FREIGEGEBEN · Vertical Slice Kernstrecke | Vertical Slice (Meilenstein 1–3) |
| 11 | [`04_Zone2_Todesstrasse_Nachschubfahrt_KamAZ.jpg`](images/04_Zonen_und_Gameplay/04_Zone2_Todesstrasse_Nachschubfahrt_KamAZ.jpg) | 04 Zonen und Gameplay | FREIGEGEBEN · Authentisches Logistik-Update (KamAZ als Haupt-LKW) | Vertical Slice & Vollproduktion (Zone 2) |
| 12 | [`05_Zone2_Strategische_Flussbruecke_Stau.jpg`](images/04_Zonen_und_Gameplay/05_Zone2_Strategische_Flussbruecke_Stau.jpg) | 04 Zonen und Gameplay | FREIGEGEBEN · Vollproduktion (Zone 2 Engstelle) | Vollproduktion |
| 13 | [`06_Zone3_Ueberflutetes_Delta_Motorboot.jpg`](images/04_Zonen_und_Gameplay/06_Zone3_Ueberflutetes_Delta_Motorboot.jpg) | 04 Zonen und Gameplay | FREIGEGEBEN · Vollproduktion (Post-Dammbruch-Zustand) | Vollproduktion (Zone 3 & Tier-4-Boot-Heist) |
| 14 | [`07_Zone4_Grauzone_Industrieruine_BMP.jpg`](images/04_Zonen_und_Gameplay/07_Zone4_Grauzone_Industrieruine_BMP.jpg) | 04 Zonen und Gameplay | FREIGEGEBEN · Vertical Slice Demo-Finale | Vertical Slice (Meilenstein 3 – Mini-Tier-1-Heist) |
| 15 | [`08_Zone4_Grauzone_Zerstoerte_Ruinenstadt.jpg`](images/04_Zonen_und_Gameplay/08_Zone4_Grauzone_Zerstoerte_Ruinenstadt.jpg) | 04 Zonen und Gameplay | FREIGEGEBEN · Verbindliche Zerstörungs-Referenz für Zone 4 | Vollproduktion (Zone 4 – Stil Bachmut / Awdijiwka) |
| 16 | [`09_Zone5_Null_Linie_Niemandsland_Erdgraben.jpg`](images/04_Zonen_und_Gameplay/09_Zone5_Null_Linie_Niemandsland_Erdgraben.jpg) | 04 Zonen und Gameplay | FREIGEGEBEN · Verbindliche Finale Referenz für Zone 5 | Vollproduktion (Zone 5 & „Fleischwolf“-Strafmission) |
| 17 | [`10_Heist_Depot_Infiltration_Nacht_T72.jpg`](images/04_Zonen_und_Gameplay/10_Heist_Depot_Infiltration_Nacht_T72.jpg) | 04 Zonen und Gameplay | FREIGEGEBEN · Heist-Phase 2 & 4 (Stealth-Infiltration) | Vollproduktion (Technik-Heist Tier 2) |
| 18 | [`11_Heist_Sperrposten_Durchbruch_Buchanka.jpg`](images/04_Zonen_und_Gameplay/11_Heist_Sperrposten_Durchbruch_Buchanka.jpg) | 04 Zonen und Gameplay | FREIGEGEBEN · Eskalations- & Fahndungs-Gameplay | Vertical Slice (Eskalation) & Vollproduktion |
| 19 | [`12_Heist_Elektronischer_Kampf_Drohnenabwehr.jpg`](images/04_Zonen_und_Gameplay/12_Heist_Elektronischer_Kampf_Drohnenabwehr.jpg) | 04 Zonen und Gameplay | FREIGEGEBEN · Kernmechanik REW-Störkuppel & Drohnen-Stress | Vertical Slice & Vollproduktion |
| 20 | [`01_Asset_Katalog_Vertical_Slice_Fahrzeuge_und_Items.jpg`](images/05_Fahrzeuge_und_Props/01_Asset_Katalog_Vertical_Slice_Fahrzeuge_und_Items.jpg) | 05 Fahrzeuge und Props | FREIGEGEBEN · Verbindliche 3D-Asset-Liste für Vertical Slice | Vertical Slice (Meilenstein 1–3) |
| 21 | [`02_Technik_Dossier_Heist_Fuhrpark_inkl_KamAZ.jpg`](images/05_Fahrzeuge_und_Props/02_Technik_Dossier_Heist_Fuhrpark_inkl_KamAZ.jpg) | 05 Fahrzeuge und Props | FREIGEGEBEN · Finale 5-Fahrzeuge-Referenz (inkl. KamAZ) | Vertical Slice & Vollproduktion |
| 22 | [`01_UI_Bestechungstisch_Major_und_Smartphone.jpg`](images/06_UI_UX_Mockups/01_UI_Bestechungstisch_Major_und_Smartphone.jpg) | 06 UI UX Mockups | FREIGEGEBEN · Mit Korrekturhinweis (Major-Gesicht aktualisieren) | Vertical Slice (Meilenstein 2 & 3) |
| 23 | [`02_UI_Technik_Heist_Planungstafel.jpg`](images/06_UI_UX_Mockups/02_UI_Technik_Heist_Planungstafel.jpg) | 06 UI UX Mockups | FREIGEGEBEN · Zentrale Heist-Steuerung | Vollproduktion (vereinfachte Version für Vertical Slice möglich) |
| 24 | [`03_UI_Untergrund_Werkstatt_Schrott_Customs.jpg`](images/06_UI_UX_Mockups/03_UI_Untergrund_Werkstatt_Schrott_Customs.jpg) | 06 UI UX Mockups | FREIGEGEBEN · Fahrzeug-Upgrade-Interface | Vertical Slice (Drohnenkäfig) & Vollproduktion (volle Palette) |

---

## 1. Art Direction & Moodboards (Zweistufiger Grafik-Pfad B → A)

### 01. Moodboard Variante B – Ostblock-Retro-Grit (Verbindlicher Start- & Vertical-Slice-Stil)

- **Datei:** `images/01_Art_Direction_Moodboards/01_Moodboard_Variante_B_Ostblock_Retro_Grit_STARTSTIL.jpg` (1344×756 px, ca. 334 KB)
- **Status:** FREIGEGEBEN · Primärer Produktionsstil (Prototyp & Vertical Slice)
- **Einsatzbereich:** Vertical Slice + Vollproduktion (Basis)

![Moodboard Variante B – Ostblock-Retro-Grit (Verbindlicher Start- & Vertical-Slice-Stil)](images/01_Art_Direction_Moodboards/01_Moodboard_Variante_B_Ostblock_Retro_Grit_STARTSTIL.jpg)

**Beschreibung:** Zentraler Stil-Anker für die gesamte Produktion: Kantiges Mid-Poly-3D (PS2-Ära-GTA trifft Shadows of Doubt), malerische raue Texturen, harte Schatten, dezentes VHS-/Bodycam-Korn, bitter-karikierte 2D-Dialogporträts sowie vergilbte Schreibmaschinen-/Stempel-UI im Stil von Papers, Please.

**Notizen für Designer (2D / 3D / UI / Level):**
- Verbindliche 6-Farben-Kernpalette einhalten: Papier-Beige (#EAD6B5), Stempel-Rot (#C02828), Olivgrün (#4B543B), Rostbraun (#7A4228), Schieferblau (#43525D) und Anthrazit (#16181B).
- Variante B muss visuell komplett in sich geschlossen wirken – kein unfertiger Platzhalter-Look, sondern bewusste, eigenständige Indie-Ästhetik.
- Hinweis zum abgebildeten Porträt-Entwurf im Board: Die finalen Gesichter der Figuren befinden sich ausschließlich in Ordner 03_Charaktere_2D_Portraets/.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Stil-Look wird in moderner PBR-Engine (UE5 oder Unity URP) über austauschbare Material-Instanzen und ein Post-Processing-Profil (Korn, Vignette, Kontrast) realisiert.
- VHS-/Stör-Intensität dynamisch an FPV-Drohnen-Distanz und aktiven REW-Störsender koppeln.
- Reale 1:1-Proportionen, 4×4m-Architektur-Raster und Standard-Humanoid-Rigs ab Tag 1 erzwingen.

---

### 02. Moodboard Variante A – Dreckiger Ostblock-Realismus (Optionales High-Budget-Upgrade)

- **Datei:** `images/01_Art_Direction_Moodboards/02_Moodboard_Variante_A_Ostblock_Realismus_UPGRADE_ZIEL.jpg` (1344×756 px, ca. 310 KB)
- **Status:** FREIGEGEBEN · Optionales Upgrade-Ziel (Pfad B → A)
- **Einsatzbereich:** Erst ab durchfinanzierter Vollproduktion / Publisher-Deal

![Moodboard Variante A – Dreckiger Ostblock-Realismus (Optionales High-Budget-Upgrade)](images/01_Art_Direction_Moodboards/02_Moodboard_Variante_A_Ostblock_Realismus_UPGRADE_ZIEL.jpg)

**Beschreibung:** Semi-realistischer AA-Referenzlook (GTA IV / S.T.A.L.K.E.R. 2): Nasse, kalte Ostblock-Atmosphäre mit klarer Zonen-Farbcodierung (billiges Neon-Pink/Gelb im Hinterland, Rost/Schlamm auf der Todesstraße) und konsequent diegetischen Cockpit-Instrumenten (Smartphone-Offlinekarte + physischer Piepser-Detektor).

**Notizen für Designer (2D / 3D / UI / Level):**
- Dient als Ziel-Referenz für ein geschlossenes Asset-Upgrade (High-Poly-PBR-Modelle, nasse Asphalt-/Beton-Shader, detailliertes Wetter). Kein schrittweises Mischen mit Variante B (kein Halb-Realismus-Niemandsland).
- Diegetische UI-Ideen aus diesem Board (Minimal-HUD, physischer Piepser, Smartphone-Navigation) werden bereits ab Tag 1 im Hybrid-UI von Variante B genutzt.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Gameplay-Code, Fahrphysik, Drohnen-KI, EM-Signatur, Welt-Layout und 2D-Dialogporträts bleiben beim Wechsel B → A zu 100 % unverändert.
- Wenn dieses Upgrade fest angestrebt wird, ist Unreal Engine 5 (Lumen, Nanite, Chaos Vehicles, UE5-Mannequin) die bevorzugte Engine.

---

## 2. Key Art & Marken-Identität

### 03. Haupt-Key-Art – „Donbass Drift“ (Buchanka, Drohnenkäfig & FPV-Drohne)

- **Datei:** `images/02_Key_Art/01_Key_Art_Todesstrasse_Buchanka_Drohne.jpg` (1344×756 px, ca. 346 KB)
- **Status:** FREIGEGEBEN · Haupt-Key-Art / Pitch & Steam-Capsule
- **Einsatzbereich:** Pitch-Deck, Storefront, Cover-Referenz

![Haupt-Key-Art – „Donbass Drift“ (Buchanka, Drohnenkäfig & FPV-Drohne)](images/02_Key_Art/01_Key_Art_Todesstrasse_Buchanka_Drohne.jpg)

**Beschreibung:** Ikonische Leit-Szene des Spiels: Verrostete UAZ-452 „Buchanka“ mit aufgeschweißtem Drohnenkäfig auf einer zerschossenen, nebligen Ausfallstraße, flankiert von LKW-Wracks und rauchenden Plattenbauten. Der Protagonist blickt angespannt hinauf zu einer schwebenden FPV-Drohne; markantes rotes Stencil-Logo „DONBASS DRIFT“ links oben.

**Notizen für Designer (2D / 3D / UI / Level):**
- Referenz für Marken-Typografie (abgenutzte rote Schablonen-/Stempel-Schrift) und das sofort lesbare Spielprinzip in einem einzigen Bild.
- Für das Steam-Capsule-Layout sicherstellen, dass Logo-Ebene getrennt von der Illustration exportiert wird.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Switch-Readiness beachten: Der Titel-Layer („DONBASS DRIFT“) muss für einen möglichen Pre-Release-Wechsel auf Variante 1 („UGOLBAS DRIFT“ / „CARGO 500“ / „K.O.N.T.R.A.K.T.N.I.K.“) separat austauschbar bleiben.

---

### 04. Ensemble-Key-Art-Poster (Vertical Slice & Cast-Übersicht)

- **Datei:** `images/02_Key_Art/02_Key_Art_Ensemble_Poster_Vertical_Slice.jpg` (1344×756 px, ca. 393 KB)
- **Status:** FREIGEGEBEN · Mit kleinem Korrekturhinweis (Tolja-Gesicht)
- **Einsatzbereich:** Pitch-Deck, Pressekit, Ladebildschirm-Referenz

![Ensemble-Key-Art-Poster (Vertical Slice & Cast-Übersicht)](images/02_Key_Art/02_Key_Art_Ensemble_Poster_Vertical_Slice.jpg)

**Beschreibung:** Klassische GTA-inspirierte Ensemble-Komposition auf vergilbtem Plakatpapier: Die modifizierte Buchanka rast durch den Schlamm im Zentrum, flankiert von Major „Der Buchhalter“, dem Protagonisten, dem Aufseher, Tolja, dem Kommissar und Swetlana vor brennenden Plattenbauten, Hafenkränen und Suchscheinwerfern.

**Notizen für Designer (2D / 3D / UI / Level):**
- WICHTIGE KORREKTUR FÜR FINAL-ART: Toljas Gesicht (links unten) stammt noch aus einem früheren Entwurf und wirkt zu jung – im finalen Marketing-Asset bitte exakt an das freigegebene Porträt in 03_Charaktere_2D_Portraets/02_Dossier_Gegenspieler_und_Anker.jpg angleichen.
- Major (mit Schirmmütze & Brille), Protagonist, Kommissar, Aufseher und Swetlana entsprechen bereits dem freigegebenen Look.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Eignet sich hervorragend als animierter Parallax-Hintergrund für das Hauptmenü (Ebenen für Himmel/Drohne, Gebäude, Figuren, Fahrzeug und Titel getrennt anlegen).

---

## 3. Charakter-Dossiers (2D-Dialogporträts – Finaler Cast)

### 05. Charakter-Dossier 1: Vertical-Slice-Kernfiguren (Final v3)

- **Datei:** `images/03_Charaktere_2D_Portraets/01_Dossier_Vertical_Slice_Kernfiguren.jpg` (1344×756 px, ca. 308 KB)
- **Status:** FREIGEGEBEN · Finale Fassung (v3 – Major mit Mütze & Brille)
- **Einsatzbereich:** Vertical Slice (Must-Have für Meilenstein 3)

![Charakter-Dossier 1: Vertical-Slice-Kernfiguren (Final v3)](images/03_Charaktere_2D_Portraets/01_Dossier_Vertical_Slice_Kernfiguren.jpg)

**Beschreibung:** Die vier zentralen Gesichter der 1×1-km-Demo in stark unterscheidbarer, bitter-karikierter 2D-Malerei (kein „Geschwister-Look“): Protagonist (verbraucht, Uschanka, Veilchen), Major „Der Buchhalter“ (kühl, rechnend, mit Schirmmütze & Brille), Doktor (erschöpfter, kettenrauchender Feldchirurg im befleckten Kittel) und Dorf-Kontakt (misstrauischer Einheimischer mit schwarzer Pelzmütze).

**Notizen für Designer (2D / 3D / UI / Level):**
- Verbindliche Stil-Referenz für alle künftigen 2D-Porträts: Sichtbarer, rauer Pinselstrich, hohe physiognomische Eigenständigkeit, keine generischen Durchschnittsgesichter.
- Für das Dialogsystem pro Figur 3–4 Gesichtsausdrucks-Varianten anlegen (z. B. Neutral, Misstrauisch/Gierig, Verärgert, Zufrieden/Bestochen).

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Porträts werden als 2D-Sprites (PNG mit Alpha oder Papierkarten-Rahmen) in Dialogboxen und Handy-Anrufen eingeblendet – ersetzt teures 3D-Gesichts-MoCap.
- Major und Doktor sind die beiden Bestechungs-NPCs im Vertical Slice (inkl. Gier-Spirale); der Dorf-Kontakt repräsentiert das Zivilisten-Ruf-/Spitzel-System.

---

### 06. Charakter-Dossier 2: Haupt-Gegenspieler & Emotionaler Anker (Final v2)

- **Datei:** `images/03_Charaktere_2D_Portraets/02_Dossier_Gegenspieler_und_Anker.jpg` (1344×756 px, ca. 300 KB)
- **Status:** FREIGEGEBEN · Finale Fassung (v2 – überarbeiteter Tolja & Swetlana)
- **Einsatzbereich:** Vollproduktion (Mafia-, Offiziers- & Schwarze-Witwe-Questreihen)

![Charakter-Dossier 2: Haupt-Gegenspieler & Emotionaler Anker (Final v2)](images/03_Charaktere_2D_Portraets/02_Dossier_Gegenspieler_und_Anker.jpg)

**Beschreibung:** Vier kontrastreiche Schlüsselfiguren: Der Kommissar (massiger 90er-Mafia-Statthalter im Anzug über Schutzweste), Der Aufseher (vernarbter, erbarmungsloser MP-Kommandeur der „Grube“), Tolja (realistisch-naiver junger Wehrpflichtiger in Tarnuniform und Feldmütze) sowie Swetlana (die „Schwarze Witwe“, ausschließlich über Handy-Videochat aus dem Nagelstudio präsent).

**Notizen für Designer (2D / 3D / UI / Level):**
- Dies ist die verbindliche, korrigierte Fassung für Tolja (realistisches Rekruten-Alter statt kindlich) und Swetlana (alltagsnahe, schneidend-kalte Ästhetik statt Hochglanz-Model).
- Swetlanas Porträt bleibt konsequent im Smartphone-Videochat-Rahmen (inkl. LIVE-Indikator), da sie das Kriegsgebiet nie physisch betritt.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Swetlanas Videochat-Overlay direkt an das Ingame-Smartphone („TeleGramm“ / abgehörte Sprach- und Videonachrichten) anbinden.
- Der Aufseher ist an die MP-Checkpoints und die Fail-Forward-Mechanik „Grube“ (Stufe 2 Niederlage) gekoppelt.

---

### 07. Charakter-Dossier 3: „Strangers & Freaks“-Ensemble

- **Datei:** `images/03_Charaktere_2D_Portraets/03_Dossier_Strangers_and_Freaks.jpg` (1344×756 px, ca. 305 KB)
- **Status:** FREIGEGEBEN · Vollständiges Nebenfiguren-Set
- **Einsatzbereich:** Vollproduktion (Sandbox-Nebenquests, Medien & Heist-Komplizen)

![Charakter-Dossier 3: „Strangers & Freaks“-Ensemble](images/03_Charaktere_2D_Portraets/03_Dossier_Strangers_and_Freaks.jpg)

**Beschreibung:** Sechs überzeichnete, satirische Nebenfiguren im GTA-Geist: Stasik (gefallener Popstar im Glitzerjackett unter übergroßer Schutzweste), Trupp Kim (stoisch-disziplinierter ausländischer Verbündeter), Korsar (cholerischer Söldnerführer), Borya & Kolya (Plünderer-Duo mit ausgebauter Kloschüssel), Taktik-Wanja (selbstverliebter Voenkor mit Smartphone und Patch-Weste) und Clara (lächelnde westliche Propagandistin mit Ansteckmikrofon).

**Notizen für Designer (2D / 3D / UI / Level):**
- Switch-Readiness bei Taktik-Wanja beachten: Kleine Nationalflaggen-Patches auf Uniformen/Westen auf separaten Ebenen halten, damit sie bei Variante 1 („GTA-Spiegel“) durch fiktive Severija-Abzeichen ersetzt werden können.
- Borya & Kolya treten stets im Doppel-Porträt auf, um ihre komische Dynamik zu betonen.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Jede Figur trägt ein eigenes System: Trupp Kim (Tauschhandel/Heist-Komplize), Taktik-Wanja (OpSec-Leaks locken Drohnen/Artillerie an), Clara (Fremdwährung & Potemkin-Drehs), Borya & Kolya (überladene Transporte & Zivilisten-Ruf-Verlust), Korsar (48h-Meuterei-Event).

---

## 4. Umgebungs- & Gameplay-Konzepte (5 Zonen + Heist-Sequenzen)

### 08. Vertical Slice Sektor 1: Garnisons-Vorposten (Morgenappell)

- **Datei:** `images/04_Zonen_und_Gameplay/01_Zone1_Garnisons_Vorposten_Morgenappell.jpg` (1344×756 px, ca. 347 KB)
- **Status:** FREIGEGEBEN · Vertical Slice Startbereich
- **Einsatzbereich:** Vertical Slice (Meilenstein 1–3)

![Vertical Slice Sektor 1: Garnisons-Vorposten (Morgenappell)](images/04_Zonen_und_Gameplay/01_Zone1_Garnisons_Vorposten_Morgenappell.jpg)

**Beschreibung:** Start-Hub der 1×1-km-Demo („Der Korridor“): Verschlammter Kasernenhof bei grauem Morgenlicht mit bröckelnder Baracke („КАЗАРМА“), hölzernem Aushangbrett für die Einsatzliste, überdachtem Dieseltank-Depot, Feldlazarett-Container mit verblasstem rotem Kreuz, Wachturm, Schranke und angetretenen Soldaten.

**Notizen für Designer (2D / 3D / UI / Level):**
- Klare räumliche Lesbarkeit der vier Kern-Interaktionen innerhalb eines Hofes: Baracke/Major, Einsatzliste, Treibstoff-Depot, Feldlazarett/Doktor.
- Schriftzug „КАЗАРМА“ und Schilder als austauschbare Decals anlegen.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Startpunkt jedes Tageszyklus (Phase 1: Morgenappell & Verlegungs-Timer-Check) sowie Respawn-Ort für Stufe-1-Niederlagen („300er“ im Feldlazarett-Container).
- Minimal-HUD-Referenz: Kompass + physischer „Piepser“-Balken links unten, knappe Munitionsanzeige rechts unten, kontextueller Hinweis links oben.

---

### 09. Zone 1: Hinterland-Metropole bei Regen & Nacht (Mafia-Club)

- **Datei:** `images/04_Zonen_und_Gameplay/02_Zone1_Hinterland_Metropole_Mafia_Club_Nacht.jpg` (1344×756 px, ca. 350 KB)
- **Status:** FREIGEGEBEN · Vollproduktion Zone 1 (Stil Donezk)
- **Einsatzbereich:** Vollproduktion (Mafia- & Verwaltungs-Pfad)

![Zone 1: Hinterland-Metropole bei Regen & Nacht (Mafia-Club)](images/04_Zonen_und_Gameplay/02_Zone1_Hinterland_Metropole_Mafia_Club_Nacht.jpg)

**Beschreibung:** Kontrastprogramm zur Front: Nasse Plattenbau-Straße bei Nacht mit billigen pinken und gelben Neon-Schildern („КЛУБ“, „БАР“), die sich in Schlagloch-Pfützen spiegeln. Vor der Tür parkt der schwarze gepanzerte SUV des Kommissars neben einem verrosteten Lada, bewacht von zwei Türstehern.

**Notizen für Designer (2D / 3D / UI / Level):**
- Einzige Zone mit starken, gesättigten Neon-Akzenten (Pink/Gelb) als bewusster Kontrast zum grauen Front-Alltag.
- Reflektierende Pfützen-Shader erzeugen selbst bei Mid-Poly-Geometrie extrem hohe Nacht-Atmosphäre.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Geringe Drohnendichte, aber hohe Militärpolizei- und Mafia-Präsenz. Zentraler Knotenpunkt für Geldwäsche, Schwarzmarkt-Deals und Aufträge von „Der Kommissar“.

---

### 10. Vertical Slice Sektor 2: „Todesstraße“ & Dorfrand (Ural mit Käfig)

- **Datei:** `images/04_Zonen_und_Gameplay/03_Zone2_Todesstrasse_Dorfrand_Ural.jpg` (1344×756 px, ca. 372 KB)
- **Status:** FREIGEGEBEN · Vertical Slice Kernstrecke
- **Einsatzbereich:** Vertical Slice (Meilenstein 1–3)

![Vertical Slice Sektor 2: „Todesstraße“ & Dorfrand (Ural mit Käfig)](images/04_Zonen_und_Gameplay/03_Zone2_Todesstrasse_Dorfrand_Ural.jpg)

**Beschreibung:** 600-Meter-Testkorridor aus dem Vertical Slice: Ein Ural-4320 mit aufgeschweißtem Drohnenkäfig nähert sich auf einer zerfahrenen Asphaltstraße einem MP-Sandsack-Kontrollpunkt. Links liegen ausgebrannte LKW-Wracks, rechts schließen einfache Holzzäune, Ziegelhäuser und eine offene Hinterhof-Werkstatt („Schrott-Customs light“) an; über den Masten hängen zerfetzte Anti-Drohnen-Netze.

**Notizen für Designer (2D / 3D / UI / Level):**
- Zeigt die perfekte räumliche Verzahnung von Hauptstraße (hohes Drohnen-/MP-Risiko), Dorfhäusern (Ruf-/Spitzel-Gameplay) und Werkstatt-Einfahrt.
- Alle Dorfgebäude und Zäune modular auf 4×4m-Raster aufbauen.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Primäre Teststrecke für Meilenstein 1 („Drive & Survive“): Fahrphysik, 3D-Drohnensurren, MP-Checkpoint-Logik und Zivilisten-Spitzel-Trigger.

---

### 11. Zone 2: „Todesstraße“ – Zwangsnachschubfahrt im KamAZ-6×6

- **Datei:** `images/04_Zonen_und_Gameplay/04_Zone2_Todesstrasse_Nachschubfahrt_KamAZ.jpg` (1344×756 px, ca. 392 KB)
- **Status:** FREIGEGEBEN · Authentisches Logistik-Update (KamAZ als Haupt-LKW)
- **Einsatzbereich:** Vertical Slice & Vollproduktion (Zone 2)

![Zone 2: „Todesstraße“ – Zwangsnachschubfahrt im KamAZ-6×6](images/04_Zonen_und_Gameplay/04_Zone2_Todesstrasse_Nachschubfahrt_KamAZ.jpg)

**Beschreibung:** Aktualisierte Darstellung der Versorgungsachse mit dem breiteren, realitätsnah verbreiteteren KamAZ-6×6 (Frontlenker mit Plane) als primärem Logistik-LKW im Konvoi. Tiefe Schlammspuren, zerstörte BTR-/PKW-Wracks am Rand, brennende Ruinen im Hintergrund, gespannte Anti-Drohnen-Netze über Strommasten und rot ausschlagender „Piepser“-Alarm.

**Notizen für Designer (2D / 3D / UI / Level):**
- KamAZ muss im Straßenbild von Zone 2 häufiger vorkommen als der Ural und optisch deutlich breiter/kastenförmiger mit flacher Frontkabine wirken.
- Sichtbare Schlamm- und Pfützen-Decals auf aufgerissenem Asphalt als Standard-Material für Zone 2 übernehmen.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Wiederkehrende Zwangsaufgabe („Nachschub-Fahrt“): Spieler kann unterwegs Diesel/Munition abzweigen und im Bericht als Drohnenverlust tarnen.
- Konvoi-Abstands-HUD rechts unten (42 km/h, 95m) als optionales Missions-Widget für Pflichtfahrten.

---

### 12. Zone 2: Strategische Flussbrücke & parallele Ponton-Überquerung

- **Datei:** `images/04_Zonen_und_Gameplay/05_Zone2_Strategische_Flussbruecke_Stau.jpg` (1344×756 px, ca. 347 KB)
- **Status:** FREIGEGEBEN · Vollproduktion (Zone 2 Engstelle)
- **Einsatzbereich:** Vollproduktion

![Zone 2: Strategische Flussbrücke & parallele Ponton-Überquerung](images/04_Zonen_und_Gameplay/05_Zone2_Strategische_Flussbruecke_Stau.jpg)

**Beschreibung:** Kompakt skalierte, hochgradig klaustrophobische Engstelle: Die Buchanka des Spielers steckt mitten im Stoßstange-an-Stoßstange-Stau militärischer Nachschub-LKW vor einer MP-Brückenkontrolle fest. Links quert ein Schützenpanzer eine tiefliegende Pontonbrücke, am jenseitigen Ufer steht eine getarnte Flak-Stellung unter Rauchschwaden.

**Notizen für Designer (2D / 3D / UI / Level):**
- Brücke bewusst kompakt halten (kein kilometerlanger Leerlauf), dafür maximal dicht mit Fahrzeugen, Stacheldraht und Ufer-Deckung inszenieren.
- Starker Stress-Kontrast bei Tacho „1/0 km/h“ und steigender Piepser-Anzeige.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- KI-Stau-System muss Aussteigen zu Fuß und Umgehen/Bestechen der MP erlauben, falls Luftalarm oder Drohnenwarnung mitten auf der Brücke auslöst.

---

### 13. Zone 3: Überflutetes Delta nach dem Dammbruch (Motorboot)

- **Datei:** `images/04_Zonen_und_Gameplay/06_Zone3_Ueberflutetes_Delta_Motorboot.jpg` (1344×756 px, ca. 350 KB)
- **Status:** FREIGEGEBEN · Vollproduktion (Post-Dammbruch-Zustand)
- **Einsatzbereich:** Vollproduktion (Zone 3 & Tier-4-Boot-Heist)

![Zone 3: Überflutetes Delta nach dem Dammbruch (Motorboot)](images/04_Zonen_und_Gameplay/06_Zone3_Ueberflutetes_Delta_Motorboot.jpg)

**Beschreibung:** Nach dem Midgame-Event („Der Dammbruch“) dauerhaft überflutete Ortschaft im Stil von Oleschky: Der Protagonist steuert ein rostiges Aluminium-Motorboot beladen mit Kanistern zwischen bis zu den Fenstern versunkenen Dorfhäusern, abgesoffenen LKW, treibenden Fässern, Schilf und schief stehenden Strommasten Richtung nebligem Industriehafen.

**Notizen für Designer (2D / 3D / UI / Level):**
- Eigene Wasser-/Schilf-Farbpalette (trübes Oliv-Blaugrün + heller Flussnebel) für sofortige Orientierung ohne Minimap.
- Zwei Level-Zustände für Zone 3 vorsehen: Trockenes Tiefland (Pre-Event) vs. angehobene Wasser-Plane + Treibgut-Layer (Post-Event).

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Offenes Wasser bietet null Deckung gegen FPV-Drohnen; Navigation zwischen Häuserdächern und Schilf dient als einzige Sichtdeckung.
- Führt direkt zum Küstensektor und dem Tier-4-Patrouillenboot-Heist.

---

### 14. Vertical Slice Sektor 3: Rand der Grauzone – Industrieruine mit BMP

- **Datei:** `images/04_Zonen_und_Gameplay/07_Zone4_Grauzone_Industrieruine_BMP.jpg` (1344×756 px, ca. 341 KB)
- **Status:** FREIGEGEBEN · Vertical Slice Demo-Finale
- **Einsatzbereich:** Vertical Slice (Meilenstein 3 – Mini-Tier-1-Heist)

![Vertical Slice Sektor 3: Rand der Grauzone – Industrieruine mit BMP](images/04_Zonen_und_Gameplay/07_Zone4_Grauzone_Industrieruine_BMP.jpg)

**Beschreibung:** Schleich- und Aufklärungssituation am Rand der Grauzone: Der Spieler kauert hinter gesprengtem Stahlbeton und beobachtet einen abgestellten, mit Drohnenkäfig versehenen Schützenpanzer (BMP) in einem verlassenen Fabrikhof, während über den zerschossenen Plattenbauten eine FPV-Drohne kreist.

**Notizen für Designer (2D / 3D / UI / Level):**
- Sichtlinien und Deckungshöhen (Brusthöhe für geduckte Bewegung) genau wie im Konzept für Stealth-Ansätze auslegen.
- Subtile Bildschirmrand-Rahmen/Korn deuten den erhöhten Gefahrenstatus der Grauzone an.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Der BMP bildet das spielbare Tier-1-Heist-Finale des Vertical Slice (erst Sprit/Batterie organisieren, dann Durchbruch über den schmalen Korridor).

---

### 15. Zone 4: Vollständig zerstörte Ruinenstadt (Kriegsreferenz-Update)

- **Datei:** `images/04_Zonen_und_Gameplay/08_Zone4_Grauzone_Zerstoerte_Ruinenstadt.jpg` (1344×756 px, ca. 395 KB)
- **Status:** FREIGEGEBEN · Verbindliche Zerstörungs-Referenz für Zone 4
- **Einsatzbereich:** Vollproduktion (Zone 4 – Stil Bachmut / Awdijiwka)

![Zone 4: Vollständig zerstörte Ruinenstadt (Kriegsreferenz-Update)](images/04_Zonen_und_Gameplay/08_Zone4_Grauzone_Zerstoerte_Ruinenstadt.jpg)

**Beschreibung:** Realitätsnah überarbeitete Ruinenstadt auf Basis realer Luftaufnahmen: Völlig ausgebrannte, aschgraue fünfstöckige Plattenbau-Skelette ohne Dächer und Fenster, eingestürzte Betondecken mit freiliegendem Bewehrungsstahl, massive Schutthalden, Krater, tote Baumstümpfe, ein verrostetes PKW-Wrack und eine kreisende FPV-Drohne – komplett ohne regulären Verkehr.

**Notizen für Designer (2D / 3D / UI / Level):**
- Deutlich höherer Zerstörungsgrad als am Stadtrand: Monochromes Aschgrau/Rußschwarz dominiert, kaum Vegetation.
- Eingestürzte Betonplatten und Kellerzugänge als entscheidende Deckungs-Inseln gegen Drohnen modellieren.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Hohe FPV-Patrouillendichte, kaum befahrbar (Primär-Gameplay zu Fuß oder mit Motocross-Maschine), High-Risk-Plündern, Keller-Labyrinthe und Propaganda-Drehs.

---

### 16. Zone 5: Null-Linie / Niemandsland (Erdgraben & Anti-Drohnen-Netz)

- **Datei:** `images/04_Zonen_und_Gameplay/09_Zone5_Null_Linie_Niemandsland_Erdgraben.jpg` (1344×756 px, ca. 484 KB)
- **Status:** FREIGEGEBEN · Verbindliche Finale Referenz für Zone 5
- **Einsatzbereich:** Vollproduktion (Zone 5 & „Fleischwolf“-Strafmission)

![Zone 5: Null-Linie / Niemandsland (Erdgraben & Anti-Drohnen-Netz)](images/04_Zonen_und_Gameplay/09_Zone5_Null_Linie_Niemandsland_Erdgraben.jpg)

**Beschreibung:** Realitätsnahe Neugestaltung der vordersten Frontlinie: Enger, schlammiger, wassergefüllter Erdgraben mit notdürftiger Holzverschalung und Sandsäcken, überspannt von einem durchhängenden dunklen Anti-Drohnen-Netz an groben Baumstämmen. Dahinter öffnet sich ein trostloses Niemandsland aus zersplitterten Kiefern-Stümpfen, Stacheldrahtverhauen, bodennahem Rauch und einer FPV-Drohne – strikt OHNE fahrende Fahrzeuge oder saubere Grenzzäune.

**Notizen für Designer (2D / 3D / UI / Level):**
- ERSETZT alle früheren Front-/Grenzzaun-Entwürfe! Keine Grenzwachtürme, keine glatten Straßen und kein LKW-Verkehr an der Null-Linie.
- Erdwände müssen roh, nass und abrutschend wirken; das gespannte Maschennetz über dem Graben bildet ein unverwechselbares visuelles Leitmotiv.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Schauplatz der „Fleischwolf“-Strafmission (wenn Verlegungs-Timer = 0) sowie der letzten Meter beim Überlaufen.
- Bewegung stark verlangsamt im Schlamm (Ausdauer-Drain), permanente Deckungspflicht bei Drohnensurren.

---

### 17. Heist-Sequenz: Nächtliche Depot-Infiltration (Tier-2 T-72 Panzer)

- **Datei:** `images/04_Zonen_und_Gameplay/10_Heist_Depot_Infiltration_Nacht_T72.jpg` (1344×756 px, ca. 306 KB)
- **Status:** FREIGEGEBEN · Heist-Phase 2 & 4 (Stealth-Infiltration)
- **Einsatzbereich:** Vollproduktion (Technik-Heist Tier 2)

![Heist-Sequenz: Nächtliche Depot-Infiltration (Tier-2 T-72 Panzer)](images/04_Zonen_und_Gameplay/10_Heist_Depot_Infiltration_Nacht_T72.jpg)

**Beschreibung:** Stealth-Gameplay bei Regen und Nacht im militärischen Depot-Ost: Unter einem rostigen Stahldach steht ein betankungsbereiter T-72 Kampfpanzer im Lichtkegel einer einzelnen Lampe, während Suchscheinwerfer von Wachtürmen über den nassen Beton streifen und zwei Wachen mit Taschenlampen patrouillieren.

**Notizen für Designer (2D / 3D / UI / Level):**
- Starkes Kontrastlicht (kaltblaue Suchscheinwerfer-Kegel vs. warme gelbe Werkstattlampe über dem Ziel-Panzer) lenkt den Spielerblick ohne leuchtende UI-Marker.
- Kyrillische Depot-Schilder („ОПАСНО“, „ДЕПО“) auf separaten Decal-Layern halten.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Lichtkegel-Erkennung der Suchscheinwerfer direkt mit der Stealth-KI verknüpfen; Wachen lassen sich über manipulierten Wodka, Bestechung (Schichtpläne) oder Ablenkung umgehen.

---

### 18. Heist-Sequenz: Sperrposten-Durchbruch im Hinterland / Logistik-Gürtel

- **Datei:** `images/04_Zonen_und_Gameplay/11_Heist_Sperrposten_Durchbruch_Buchanka.jpg` (1344×756 px, ca. 376 KB)
- **Status:** FREIGEGEBEN · Eskalations- & Fahndungs-Gameplay
- **Einsatzbereich:** Vertical Slice (Eskalation) & Vollproduktion

![Heist-Sequenz: Sperrposten-Durchbruch im Hinterland / Logistik-Gürtel](images/04_Zonen_und_Gameplay/11_Heist_Sperrposten_Durchbruch_Buchanka.jpg)

**Beschreibung:** GTA-typische Eskalations-Action im Logistik-Gürtel: Die modifizierte, mit Fenstergittern und Stahlplatten verstärkte Buchanka durchbricht bei 84 km/h eine rot-weiße Holzschranke an einem MP-Kontrollpunkt, während ein Militärpolizei-Fahrzeug mit Blaulicht entgegenrast und Sandsack-Posten das Feuer eröffnen.

**Notizen für Designer (2D / 3D / UI / Level):**
- Zeigt die klare Zonen-Abgrenzung: Befestigte Straßensperren mit Schranken und MP-Fahrzeugen gehören in Zone 1/2 (Hinterland & Logistik-Gürtel), NICHT ins Niemandsland.
- Zerstörbare Holzschranken, fliegende Pylonen und Funkenflug sorgen für wuchtiges Fahr-Feedback.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Demonstriert den Übergang zu hoher Fahndungsstufe: Wird der Spieler hier gestoppt statt getötet, greift Fail-Forward Stufe 2 (MP-Straflager „Grube“).

---

### 19. Heist-Sequenz: Elektronischer Kampf & FPV-Drohnenabwehr (REW/ECM)

- **Datei:** `images/04_Zonen_und_Gameplay/12_Heist_Elektronischer_Kampf_Drohnenabwehr.jpg` (1344×756 px, ca. 363 KB)
- **Status:** FREIGEGEBEN · Kernmechanik REW-Störkuppel & Drohnen-Stress
- **Einsatzbereich:** Vertical Slice & Vollproduktion

![Heist-Sequenz: Elektronischer Kampf & FPV-Drohnenabwehr (REW/ECM)](images/04_Zonen_und_Gameplay/12_Heist_Elektronischer_Kampf_Drohnenabwehr.jpg)

**Beschreibung:** Hochspannungs-Fahrt in der Dämmerung über einen schlammigen Waldweg zwischen Ruinen: Auf dem Dach der Buchanka arbeitet ein montierter REW-/ECM-Störsender (mit dezentem elektronischem Feedback) gegen zwei anfliegende FPV-Kamikaze-Drohnen, während im Hintergrund ein Einschlag detoniert. HUD zeigt „ALARM: DROHNEN“ und ECM-Akkustand (74 %).

**Notizen für Designer (2D / 3D / UI / Level):**
- Hinweis für VFX-Artist: Die elektrischen Blitze über dem Störsender im Konzept dienen als illustratives Feedback für das Briefing – im fertigen Spiel eher dezenter über Kontroll-LEDs, Antennen-Flimmern und Bildschirm-Glitch/Audio-Störung statt Comic-Blitzen umsetzen.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Kern-Tradeoff der REW-Störkuppel: Schützt kurzzeitig vor FPV-Anflügen, entlädt aber die ECM-Batterie rapide (Anzeige rechts unten) und erhöht bei Dauerbetrieb die EM-Signatur für Artillerieaufklärung.

---

## 5. Fahrzeuge, „Schrott-Customs“ & Ausrüstungs-Kataloge

### 20. Asset-Katalog: Fahrzeuge, Waffen & Items (Vertical Slice)

- **Datei:** `images/05_Fahrzeuge_und_Props/01_Asset_Katalog_Vertical_Slice_Fahrzeuge_und_Items.jpg` (1344×756 px, ca. 265 KB)
- **Status:** FREIGEGEBEN · Verbindliche 3D-Asset-Liste für Vertical Slice
- **Einsatzbereich:** Vertical Slice (Meilenstein 1–3)

![Asset-Katalog: Fahrzeuge, Waffen & Items (Vertical Slice)](images/05_Fahrzeuge_und_Props/01_Asset_Katalog_Vertical_Slice_Fahrzeuge_und_Items.jpg)

**Beschreibung:** Kompakter Produktions-Katalog im Dossier-Stil inklusive verbindlicher Farbpalette: UAZ-452 „Buchanka“ (Serie vs. Upgrade mit Drohnenkäfig), Ural-4320 Versorgungs-LKW sowie 9 Kern-Props (AK-74, doppelläufige Dorfflinte, FPV-Drohne, Drohnen-Detektor „Piepser“, portabler REW-Störsender, Billig-Smartphone, 20L-Kanister, Bolzenschneider, Feldverband).

**Notizen für Designer (2D / 3D / UI / Level):**
- Alle Props als saubere Mid-Poly-Assets mit gemalten Rost-, Abnutzungs- und Klebeband-Details (z. B. blaues Isolierband am AK-Magazin, gesprungenes Handy-Display) umsetzen.
- Hinweis: Für Zone 2 den KamAZ aus dem Technik-Dossier 02 als primären Logistik-LKW ergänzen.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Jedes Item hat eine eindeutige Systemfunktion: Doppelflinte (letzte FPV-Abwehr), Piepser (Frühwarnung + EM-Anzeige), Bolzenschneider (Depot-Zäune), Kanister (Heist-Betankung & Schmuggel), Feldverband (Blutungs-Stopp mit Qualitäts-Twist).

---

### 21. Technik-Dossier: Erweiterter Fuhrpark inkl. KamAZ (Final v2)

- **Datei:** `images/05_Fahrzeuge_und_Props/02_Technik_Dossier_Heist_Fuhrpark_inkl_KamAZ.jpg` (1344×756 px, ca. 303 KB)
- **Status:** FREIGEGEBEN · Finale 5-Fahrzeuge-Referenz (inkl. KamAZ)
- **Einsatzbereich:** Vertical Slice & Vollproduktion

![Technik-Dossier: Erweiterter Fuhrpark inkl. KamAZ (Final v2)](images/05_Fahrzeuge_und_Props/02_Technik_Dossier_Heist_Fuhrpark_inkl_KamAZ.jpg)

**Beschreibung:** Fünf zentrale Fahrzeug-Archetypen nebeneinander im einheitlichen Retro-Grit-Look: UAZ „Buchanka“ (Fluchtwagen mit Dachkäfig), Ural-4320 („Der Brecher“ mit Front-Sandsäcken und Kabinenschutz), KamAZ (breiterer, schwerer 6×6-Transporter – im Einsatz deutlich verbreiteter als Ural), Lada 2105 (abgerockter Drift-Späher mit Dachgepäckträger) und MT-LB (Ketten-Bergefahrzeug mit komplettem Drohnenkäfig).

**Notizen für Designer (2D / 3D / UI / Level):**
- ERSETZT das frühere 4-Fahrzeuge-Dossier: Der KamAZ-6×6 (Mitte) ist maßgeblich als häufigster Nachschub-LKW zu verwenden – kastenförmige Frontlenker-Kabine, deutlich breiterer Radstand und massivere Silhouette als der Ural.
- Alle Fahrzeuge im exakten 1:1-Realmaßstab bauen, damit ein späterer Mesh-Tausch (B → A) keine Kollisionsboxen bricht.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Klare Fahrphysik-Differenzierung: Lada (wendig/unauffällig, 0 Panzerung), Buchanka (Allrounder + Tuning-Basis), KamAZ/Ural (riesiger Stauraum für Schmuggel, träge), MT-LB (geländegängig/schwer, hoher Spritverbrauch).

---

## 6. UI/UX-Mockups (Hybrid-Ansatz: Bürokratie + Diegetisches Handy)

### 22. UI/UX-Mockup 1: Haptischer Bestechungstisch & Echtzeit-Smartphone

- **Datei:** `images/06_UI_UX_Mockups/01_UI_Bestechungstisch_Major_und_Smartphone.jpg` (1344×756 px, ca. 354 KB)
- **Status:** FREIGEGEBEN · Mit Korrekturhinweis (Major-Gesicht aktualisieren)
- **Einsatzbereich:** Vertical Slice (Meilenstein 2 & 3)

![UI/UX-Mockup 1: Haptischer Bestechungstisch & Echtzeit-Smartphone](images/06_UI_UX_Mockups/01_UI_Bestechungstisch_Major_und_Smartphone.jpg)

**Beschreibung:** First-Person-Interaktion am Schreibtisch von Major „Der Buchhalter“: Vergilbte Einsatzliste mit roten Stempeln („AUF NULL“, „BEZAHLT“), rotes Stempelkissen, Aschenbecher, Wodka-Flasche und Rubel-Bündel zum physischen Hinüberschieben. Rechts hält der Spieler das gesprungene Android-Handy mit Offline-Karte und „TeleGramm“-Benachrichtigung; oben stehen Verlegungs-Timer und Bargeld.

**Notizen für Designer (2D / 3D / UI / Level):**
- WICHTIGE KORREKTUR FÜR IMPLEMENTATION: Das 3D/2D-Gesicht des Majors im Hintergrund stammt noch aus Welle 1 – im Spiel muss hier das finale Gesicht mit Schirmmütze und Brille aus 03_Charaktere_2D_Portraets/01_Dossier_Vertical_Slice_Kernfiguren.jpg erscheinen.
- Haptische Stempel-Animationen („BEZAHLT“-Stempel knallt physisch auf die Liste) und Papierrascheln als zentrales UI-Highlight ausarbeiten.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Dialog-Optionen direkt an die Ökonomie-Tabelle (JSON/DataTable) koppeln: [E] Betrag übergeben, [Q] Feilschen (abhängig von Start-Hintergrund „Der Verschuldete“), [R] Gefallen anbieten (Gier-Spirale).
- Echtzeit-Smartphone pausiert das Spiel außerhalb von Dialogen NICHT und triggert in Grauzone/Null-Linie das EM-Signatur-System.

---

### 23. UI/UX-Mockup 2: Physische Technik-Heist-Planungstafel im Versteck

- **Datei:** `images/06_UI_UX_Mockups/02_UI_Technik_Heist_Planungstafel.jpg` (1344×756 px, ca. 383 KB)
- **Status:** FREIGEGEBEN · Zentrale Heist-Steuerung
- **Einsatzbereich:** Vollproduktion (vereinfachte Version für Vertical Slice möglich)

![UI/UX-Mockup 2: Physische Technik-Heist-Planungstafel im Versteck](images/06_UI_UX_Mockups/02_UI_Technik_Heist_Planungstafel.jpg)

**Beschreibung:** Diegetische Planungs-Pinnwand im Keller-Versteck: Ausdrucke der ausgespähten Zieltechnik (T-72 Panzer im Depot 2, Mi-8 Hubschrauber am Flugfeld), rote Fäden zu einer topografischen Minenkarte mit eingezeichneter Durchbruchs-Route sowie eine vergilbte Checkliste mit roten Stempeln für die vier Kern-Setups (SPRIT, CREW, KORRIDOR, SIGNAL → STARTBEREIT). Auf dem Tisch liegen Burner-Phone, Militärfunk, Depotschlüssel und Stempelkissen.

**Notizen für Designer (2D / 3D / UI / Level):**
- Hinweis auf kleinen Typo im Konzeptbild („TELEOGAMM“ auf dem Handy-Display) – in der finalen UI-Textur sauber als „TELEGRAMM“ setzen.
- Abgehakte Setup-Missionen verändern die Tafel visuell (neue Polaroids/Fotos, gestempelte Kästchen, neue rote Fäden).

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Jeder der vier Checklisten-Punkte ist optional mit Risiko-Tradeoff: Startet der Spieler den Durchbruch ohne abgeschlossenes Setup (z. B. ohne CREW oder KORRIDOR), greifen dynamische Komplikationen im Finale (langsameres Fahren, Minengefahr, fehlende IFF-Codes).

---

### 24. UI/UX-Mockup 3: Untergrund-Werkstatt & Fahrzeug-Modifikation („Schrott-Customs“)

- **Datei:** `images/06_UI_UX_Mockups/03_UI_Untergrund_Werkstatt_Schrott_Customs.jpg` (1344×756 px, ca. 338 KB)
- **Status:** FREIGEGEBEN · Fahrzeug-Upgrade-Interface
- **Einsatzbereich:** Vertical Slice (Drohnenkäfig) & Vollproduktion (volle Palette)

![UI/UX-Mockup 3: Untergrund-Werkstatt & Fahrzeug-Modifikation („Schrott-Customs“)](images/06_UI_UX_Mockups/03_UI_Untergrund_Werkstatt_Schrott_Customs.jpg)

**Beschreibung:** Werkstatt-Interface im Retro-Röhrenmonitor- und Papierkarten-Mix für die Hinterhof-Garage: Links Upgrade-Kategorien (Rüstung/Käfig, Antrieb & Reifen, ECM & Elektronik, Treibstoff & Tank, Rammschutz), in der Mitte drehbare 3D-Vorschau der Buchanka mit Callout-Linien, rechts eine angepinnte vergilbte Spezifikationskarte mit Rubel-Preis, Materialkosten und rotem „INSTALLIERT“-Stempel.

**Notizen für Designer (2D / 3D / UI / Level):**
- Kombiniert geschickt den klobigen Retro-Monitor mit dem wiederkehrenden Papier- & Stempel-Motiv.
- Für Vollproduktion um weitere Fahrzeug-Slots (Ural-4320, KamAZ-6×6, Lada 2105, MT-LB) sowie Schmuggel-Umbauten (doppelter Boden) und Überpinseln-Option erweitern.

**Notizen für Entwickler (Gameplay / Tech-Art / Audio):**
- Jedes Upgrade greift direkt in Physik- & Systemparameter ein: Drohnenkäfig erhöht Fahrzeugmasse & Sichtbehinderung, fängt aber 1–2 FPV-Treffer ab; ECM-Verstärker erhöht Störreichweite, zieht aber schneller Batterie.

---

## Wichtige Ausschlüsse & Design-Entscheidungen (Nicht umsetzen!)

Folgende frühere Zwischenstände wurden bewusst **verworfen** und aus diesem Paket entfernt, damit niemand im Team in eine falsche Richtung arbeitet:

- **Keine taktische Isometrie (Variante C verworfen):** Das Spiel wird konsequent in Third-Person-3D entwickelt, um das direkte *GTA*-Fahr- und Überlebensgefühl sowie den Upgrade-Pfad B → A zu wahren.
- **Keine homogenen Standard-Gesichter („Geschwister-Look“ verworfen):** Alle Porträts wurden auf stark unterschiedliche Gesichtsformen, Altersgruppen und Eigenheiten umgestellt (insbesondere Major mit Schirmmütze & Brille, Doktor, Dorf-Kontakt, realistischerer Tolja, alltagsnähere Swetlana).
- **Kein Fahrzeugverkehr und keine sauberen Grenzzäune an der Null-Linie (verworfen):** Ein früher Entwurf mit entgegenkommendem KamAZ-Verkehr und Grenzwachturm im Niemandsland wurde gestrichen. Für Zone 5 gilt ausschließlich `04_Zonen_und_Gameplay/09_Zone5_Null_Linie_Niemandsland_Erdgraben.jpg`; fahrende KamAZ-Konvois gehören ausschließlich in Zone 2 (`04_Zone2_Todesstrasse_Nachschubfahrt_KamAZ.jpg`).
- **KamAZ ergänzt Ural als Haupt-Logistikfahrzeug:** Im Straßenbild der Versorgungsachsen ist der breite KamAZ-6×6 häufiger vertreten als der Ural-4320.

---

## Nächste geplante Art-Artefakte (Offener Backlog für Sprint 2 / Welle 3b)

Diese Satire- und Medien-Grafiken aus GDD-Abschnitt 13.5 sind als nächstes Paket vorgesehen:

1. **„GRUZ 200“-Todesscreen & MP-„Grube“-Overlay:** Abgestempelte Personalakte (*„Vermisst gemeldet – Keine Todesprämie wegen angeblicher Fahnenflucht“*) als Fail-Forward-/Tod-Feedback.
2. **Propaganda-TV-Standbilder & Switch-Ready-Billboards:** Screens für *Abend mit dem Schreihals*, *Wiederaufbau-Chroniken*, *Front-Gala Spezial* sowie austauschbare Rekrutierungsplakate.
3. **Autoradio-Auswahlrad (Analog-UI):** Kreismenü für die 6 Ingame-Sender (*Pobeda FM*, *Blatnoj FM*, *Rost & Beton*, *Phonk & Hardbass 104.5*, *Frequenz 149.200*, *Pyongyang Melodies*).
4. **„Schrott-Customs“ Extrem-Vergleich:** Vorher-Nachher-Sheet für den Wellblech-„Schildkrötenpanzer“ und Schmuggel-Umbauten (doppelter Boden).
