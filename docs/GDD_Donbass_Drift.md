# Spielkonzept: Donbass Drift (Arbeitstitel)
## Game Design Document – Open-World Anti-Kriegs-Sandbox

> **Format-Hinweis:** Diese Markdown-Fassung ist die verbindliche Single Source of Truth für GitHub, Unreal Engine 5 und Google Antigravity. Visuelle Referenzen liegen im begleitenden Concept-Art-Portfolio (`art/CONCEPT_ART_PORTFOLIO.md`).

---

## 1. High Concept & Vision

- **Genre:** Open-World Action-Sandbox mit Survival- und System-Elementen. Das Spieldesign vereint die Handlungsfreiheit von *GTA*, den immensen Extraktions- und Ausrüstungsdruck von *Escape from Tarkov*, die rücksichtslose Emergenz von *Kenshi* und den erzählerischen Ton klassischer Anti-Kriegs-Satiren wie *Catch-22* oder *Der brave Soldat Schwejk*.
- **Prämisse:** Der Spieler schlüpft nicht in die Rolle eines ideologisch motivierten Patrioten oder Helden. Stattdessen verkörpert man einen Strafgefangenen, der durch den Dienst an der Front seine Freiheit erkaufen will, oder einen stark verschuldeten gesellschaftlichen Verlierer, der auf schnelles Geld hofft und sich mangels Alternativen für den Einsatz einschreibt.
- **Kernkonflikt:** Nicht der offizielle Feind auf der anderen Seite des Schützengrabens ist der primäre Gegner, sondern das eigene, durch und durch korrupte und gewalttätige System. Überleben bedeutet, starrköpfige Offiziere auszutricksen, erpresserische Kameraden auf Abstand zu halten, korrupte Beamte zu schmieren und der ständigen Bedrohung durch feindliche Loitering-Munition und Drohnen zu entgehen.
- **Setting:** Der besetzte Donbas (Variante 0 für Prototyp & Vertical Slice) mit technischer „Switch-Readiness“ für den optionalen Wechsel vor Release auf ein fiktionalisiertes postsowjetisches Parallel-Setting im *GTA*-Stil (Variante 1 – *Ugolbas / Severija / Valynien*).
- **Tonalität:** Zynische, bittere, schwarze Satire, gepaart mit einer permanenten Atmosphäre von Paranoia, Beklemmung und physischer Bedrohung.

---

## 2. Kern-Gameplay-Loop (Tages- & Wochenzyklus)

Der zentrale Spielfluss wird maßgeblich durch den **Verlegungs-Timer** strukturiert: Alle paar Ingame-Tage wird im Hauptquartier eine neue Einsatzliste für den anstehenden Sturmangriff an der vordersten Frontlinie veröffentlicht. Wer ganz oben steht, wird für eine Mission mit extrem hoher Verlustrate eingeteilt.

### Phase 1: Druckphase (Morgenappell & Liste)
Der Tag beginnt mit dem Einsehen der aktuellen Einsatzliste und der Zuweisung von alltäglichen Routineaufgaben (Wachdienst, Nachschubfahrten, Grabenbau). Gleichzeitig wird der Druck durch das Umfeld spürbar: Kameraden fordern Anteile an Beute oder Vorräten, während Diensthabende und Offiziere die Preise für Bestechungen schrittweise anheben.

### Phase 2: Beschaffungsphase (Open-World-Sandbox)
Um Ressourcen zu generieren, nutzt der Spieler Pausen, unerlaubtes Entfernen von der Truppe oder zugewiesene Dienstfahrten. Mögliche Aktivitäten umfassen:
- Plündern von verlassenen Ruinen und Zivilgebäuden.
- Durchführung von Tausch- und Schwarzmarkt-Deals.
- Diebstahl von Treibstoff, Munition und Ausrüstung aus eigenen Truppendepots.
- Bestehlen von Zivilisten oder eigenen Kameraden.
- Entwendung von Militärfahrzeugen (vom Geländewagen bis zum Hauptkampfpanzer) sowie die Nutzung aufgespürter Drohnensysteme.

### Phase 3: Abgaben & Tarnung (Rückkehr vor der Nacht)
Vor dem Abendappell muss der Spieler ins Lager zurückkehren, Bestechungsgelder an die relevanten Stellen zahlen und überschüssige Beute in geheimen Verstecken außerhalb der Kaserne sichern, um sie vor Diebstahl durch Kameraden zu schützen. Zudem gilt es, den eigenen Verdachts- und Rufstatus zu verwalten.

### Phase 4: Langzeitfortschritt
Wer die Tageszyklen erfolgreich übersteht, investiert angesammelte Mittel, Gefallen und Kontakte in eines der verschiedenen langfristigen Endspielszenarien (z. B. Flucht über die Grenze, Aufstieg in der Hierarchie oder den Aufbau eines kriminellen Netzwerks).

---

## 3. Zentrale Spielsysteme

### 3.1 Bestechungs- und Bürokratie-System
Anstelle einer klassischen Fortschrittsanzeige verwaltet der Spieler sein eigenes Überleben und sein Verlegungsrisiko über die Interaktion mit korrupten Schlüsselfiguren der Militärhierarchie.

| Ansprechpartner | Akzeptierte Währung | Effekt | Konsequenz bei Zahlungsverzug |
| :--- | :--- | :--- | :--- |
| **Kompaniechef** | Bargeld, hochwertige Elektronik, Premium-Alkohol | Streicht den Namen des Spielers für 3–5 Tage von der Sturm-Liste | Sofortige Einteilung für den nächsten Himmelfahrts-Trupp an der Null-Linie |
| **Feldarzt / Sanitäter** | Seltene Medikamente, Bargeld | Gefälschte Krankmeldung oder Inszenierung einer Verletzung (Verlegung ins sichere Lazarett) | Meldung als Simulant an die Vorgesetzten; Überstellung an die Militärpolizei |
| **Quartiermeister** | Diesel, Zigaretten, Spezialwerkzeug | Verkauft Passierscheine, Fahrzeugschlüssel, Treibstoffkarten und Funkfrequenzen | Vollständige Sperrung des Zugangs zu Depots, Munition und Basisausrüstung |
| **Militärpolizei (MP)** | Sehr hohe Bargeldsummen oder Verrat an Kameraden | Löscht den Fahndungsstatus nach Straftaten oder unerlaubtem Entfernen | Sofortige Verhaftung, Verhör im Prügelkeller und Versetzung in eine Strafkompanie |

#### Die Gier-Spirale
Das System verhindert ein dauerhaftes Einrichten im sicheren Hinterland: Wiederholte Bestechungen derselben Person führen zu exponentiell steigenden Forderungen oder der Einforderung gefährlicher Gefallen (z. B. der gezielte Diebstahl bestimmter Kommandofahrzeuge oder die Ausschaltung interner Rivalen).

### 3.2 Ruf- und Fraktionssystem
- **Zivilisten (Unsichtbares Spitzel-Netzwerk):** Das Ausrauben oder Erpressen von Zivilisten senkt den Ruf in der Region. Dies führt dazu, dass Anwohner Spielerstandorte per Mobiltelefon an feindliche Aufklärer melden und Händler Schwarzmarkt-Deals verweigern. Ein hoher Ruf durch Hilfe, Abgabe von Medizin oder fairen Handel schützt den Spieler: Zivilisten warnen vor Kontrollpunkten der MP, gewähren Zugang zu Verstecken und vermitteln Kontakte für eine mögliche Flucht.
- **Kameraden (Der „Sweet Spot“):** Wer innerhalb der Kaserne zu schwach oder isoliert auftritt, wird erpresst und verliert regelmäßig Ausrüstung, Bargeld oder Feldpost. Zu offensichtlich gezeigter Reichtum provoziert hingegen nächtliche Überfälle im Schlafsaal oder Denunziation beim Kompaniechef. Die optimale Taktik erfordert das Aufrechterhalten der Waage durch kleine Gefälligkeiten (Verteilung von Zigaretten und Alkohol), die Nutzung externer Verstecke und das gezielte Auspielen rivalisierender Trupp-Fraktionen.
- **Offiziere & Kommando:** Diese Fraktion bewertet den Spieler rein nach seinem ökonomischen Nutzwert und seiner Zahlungsmoral. Ein hoher Status gewährt Bewegungsfreiheit in militärischen Sperrzonen und Zugriff auf den Fuhrpark, erzeugt jedoch augenblicklich immenses Misstrauen und Neid unter den übrigen Soldaten.

### 3.3 Drohnen-Mechanik & Gefahrenzonen
Feindliche Drohnen agieren nicht nach starren Patrouillenpfaden, sondern reagieren dynamisch auf visuelle Reize, Geräusche und elektromagnetische Signaturen (EM).

```text
[ GARNISONSSTADT ] ── (Wenig Drohnen / Hohe MP-Präsenz)
         │
         ▼
[ GRAUZONE: NACHSCHUBWEGE ] ── (Regelmäßige FPV-Drohnen / Überfallgefahr)
         │
         ▼
[ NULL-LINIE: FRONTNAHE ] ── (Extrem hohe Drohnendichte / Maximale Gefahr & Beute)
```

#### Zonen-Detaillierung
- **Hinterland (Garnisonsstädte):** Drohnengefahr ist gering und beschränkt sich auf seltene Langstreckenaufklärer. Die primäre Bedrohung stellt hier die Präsenz der Militärpolizei und strenger Kontrollpunkte dar.
- **Grauzone (Nachschubwege & Ruinendörfer):** Regelmäßige Patrouillen von FPV-Drohnen entlang der Hauptverkehrsachsen. Offene Fahrten mit ungepanzerten Fahrzeugen sind hochgradig risikobehaftet.
- **Frontnähe (Null-Linie):** Sehr hohe Dichte an Aufklärungs- und Kamikaze-Drohnen. Bewegung im offenen Gelände ist ohne Vorbereitung nahezu tödlich. Gleichzeitig finden sich hier die wertvollste Ausrüstung, unbewachte Technik und potenzielle Fluchtkorridore.

#### Spielmechanik & Kontermöglichkeiten
- **Akustische Warnung:** Ein charakteristisches Surren kündigt Drohnen Sekunden vor dem Sichtkontakt an und zwingt zu unmittelbaren Entscheidungen (Deckung suchen, Hinlegen, Motor abstellen).
- **EM-Signatur-Management:** Aktive Mobiltelefone, Funkgeräte oder eingeschaltete Bordelektronik erhöhen die Entdeckungswahrscheinlichkeit drastisch.
- **Tragbare REW-Störsender:** Bieten kurzzeitigen Schutz vor FPV-Anflügen, besitzen jedoch begrenzte Akkulaufzeit und wirken bei dauerhaftem Betrieb wie ein Signalfeuer für die feindliche Artillerieaufklärung.
- **Emergent Gameplay:** Spieler können aktive Funkgeräte oder EM-Quellen in den Fahrzeugen ungeliebter Vorgesetzter oder Kameraden verstecken, um feindliche Drohnen gezielt auf diese umzuleiten.

---

## 4. Langzeit-Zielszenarien (Endgame-Pfade)

Der Spieler entscheidet im Laufe der Partie selbst, welchen Ausweg er aus der Situation sucht:
1. **Überlaufen & Technik-Heist (Flucht):** Mehrstufiger Heist zum Diebstahl wertvoller Militärtechnik (Panzer, Hubschrauber, Boot), Funkkontakt zur Gegenseite, Ausschalten lokaler Abwehrsysteme und Durchbruch über die Linie.
2. **Militärischer Aufstieg (Zum Offizier werden):** Aufstieg vom Kanonenfutter in den Korruptionsapparat durch Buchhaltungsbetrug, Verrat, Ausschalten von Vorgesetzten und Übernahme von Schutzgeld-Netzwerken.
3. **Allianz mit lokalen Mafia- & Verwaltungsstrukturen:** Lösung vom Militärdienst und Aufstieg in kriminell-politischen Schattenverwaltungen im Hinterland.
4. **Rückkehr nach Hause durch Verletzung (Der „300er“-Ausweg):** Gezielte nicht-tödliche Verletzung oder inszenierte Schwerverwundung in Absprache mit korrupten Feldärzten für offizielle Ausmusterung samt Entschädigung.

### Weitere potenzielle Endgame-Pfade
- **Der „Geist“ (Tod auf dem Papier):** Erkennungsmarkentausch mit einem Gefallenen, Fälschen der Verlustlisten und Abtauchen mit neuer Identität.
- **Schwarzmarkt-Baron im Hinterland:** Aufbau eines Schmuggel-Imperiums für Treibstoff, Waffen und Hilfsgüter.
- **Doppelagent / Informant:** Verkauf von Depot-, Konvoi- und Offiziers-Koordinaten per Satellitentelefon an die Gegenseite.
- **Propaganda-„Held“ wider Willen:** Durch Zufälle oder gefälschte Gefechtsberichte Versetzung auf eine dauerhafte PR-Tour abseits der Front.

---

## 5. Detaillierte Missionsverläufe & Wendepunkte (Ausgewählte Endgame-Pfade)

### 5.1 Pfad A: Militärischer Aufstieg (Vom Kanonenfutter zum Offizier)
**Leitmotiv:** Aufstieg erfolgt durch Buchhaltungsbetrug, Verrat, skrupelloses Ausbooten von Vorgesetzten und Bedienen der korrupten Befehlskette.
- **Schlüsselmission 1 – „Die Geister-Kompanie“:** 15 gefallene/desertierte Soldaten existieren auf dem Papier weiter. Innerhalb von 24h muss der Spieler eine unangekündigte Stabsinspektion vertuschen (gefälschte Unterschriften, präparierte Kojen, Bestechung/Erpressung des Prüfers).
- **Schlüsselmission 2 – „Freundliches Feuer“:** Ein brutaler Zugführer setzt den Spieler auf die Sturm-Liste. Sandbox-Ausschaltung vor Abfahrt (EM-Funkgerät als Drohnen-Falle im Auto verstecken, Sabotage oder gestohlenen Diesel unterschieben und MP rufen).
- **Schlüsselmission 3 – „Papier-Sieg“:** Unter hoher Drohnengefahr eine Fahne in einem Ruinendorf hissen, kurzes Propagandavideo für einen Oberst drehen und fliehen. Dilemma mit misstrauischen Kameraden.
- **Wendepunkt (Point of No Return) – „Die Nacht der langen Listen“:** Nach dem Sturz des Kompaniechefs erhält der Spieler den Posten unter einer Bedingung: Er muss seinen engsten Verbündeten (z. B. Tolja) als Sündenbock ganz oben auf die Sturm-Liste setzen und unterschreiben.
- **Endgame-Übergang – „Der Fleischwolf-Manager“:** Kontrolle über Einsatzlisten, Depot-Zugänge und Kompaniekasse; Schutzgelder eintreiben, Generäle bedienen und Meuterei abwehren.

### 5.2 Pfad B: Mafia- & Verwaltungs-Pfad (Schattenwelt des besetzten Gebiets)
**Leitmotiv:** Klassische *GTA*-Unterwelt-Progression mitten im Kriegsgebiet.
- **Schlüsselmission 1 – „Schrottwert“:** Mit Uniform und gefälschten Marschbefehlen eine MP-Straßensperre umleiten, damit drei Altmetall-Schmuggel-LKW des „Kommissars“ passieren können.
- **Schlüsselmission 2 – „Zwangsräumung“:** Übernahme eines Schwarzmarktlagers mit Mafia-Schlägern. Moralisches Dilemma zwischen Ruf beim Verwalter und Zivilisten-Ruf (Spitzel-/Drohnenrisiko).
- **Schlüsselmission 3 – „Konvoi im Nebel“:** Nächtlicher Überfall auf einen rivalisierenden MP-/Söldner-Schmuggelkonvoi in der Grauzone inklusive falscher Frontangriff-Spuren.
- **Wendepunkt (Point of No Return) – „Aus dem Register gestrichen“:** Umschreibung der Militärakte in „Sonderverwaltung / Zivilschutz“ gegen hohe Zahlung und finalen Raubzug im Schwarzmarkt-Depot des alten Kompaniechefs.
- **Endgame-Übergang – „Der kleine Statthalter“:** Kontrolle über einen eigenen Stadtbezirk (Lieferketten, Bestechung durchreisender Kommandeure, Abwehr von Rivalen, Partisanen und Langstreckendrohnen).

---

## 6. Heist-Mechanik: Überlaufen mit gestohlener Militärtechnik

Geplant an einer physischen Planungstafel im geheimen Versteck – inklusive Zielwahl, optionalen Setup-Missionen und dynamischem Durchbruch.

### 6.1 Ziel-Kategorien (Tiers) & Belohnungsstaffelung

| Tier | Ziel-Technik | Kern-Herausforderung | Belohnung & Ending-Qualität |
| :--- | :--- | :--- | :--- |
| **Tier 0 (Notlösung)** | Zu Fuß / Zivilfahrzeug | Minenfelder, eigene Sperrtrupps, kaum Verhandlungsmasse | Überleben gesichert, einfache Kriegsgefangenschaft / minimale Mittel |
| **Tier 1 (Boden – Mittel)** | Schützenpanzer (BMP/BTR), REW- oder Radar-LKW | Fahrzeugpark-Infiltration, Treibstoff, Durchbruch durch die Grauzone | Solide Geldprämie, neue Papiere, bescheidener Neuanfang |
| **Tier 2 (Boden – Schwer)** | Kampfpanzer (z. B. T-72 / T-90) | Crew-Problem, volle Betankung, Minenkorridor, Erkennungsprotokoll an der Front | Hohe Prämie, geschützte Ausreise, finanziell abgesichertes Ende |
| **Tier 3 (Luft – „Big Score“)** | Kampf-/Transporthubschrauber (Mi-8 / Ka-52) oder Kampfflugzeug | Flugplatz-Sicherheit, eigene Luftabwehr/IFF-Codes, Pilot/Komplize, Tiefflug-Zeitfenster | Höchstprämie („Ausgesorgt fürs Leben“), legendäres Heist-Ende |
| **Tier 4 (See – Spezialpfad)** | Patrouillen- oder Landungsboot (Küstensektor) | Hafen-Sicherheit, Küstenradar blenden, Seeminen-Karte beschaffen | Sehr hohe Prämie, direkte Flucht über den Seeweg abseits der Gräben |

### 6.2 Die 5 Phasen eines Technik-Heists
1. **Kontaktaufnahme & Verifizierung:** Burner-Phone/verschlüsseltes Funkgerät beschaffen, Ziel ausspähen und Beweise liefern (EM-Signatur-Risiko durch eigene Funkaufklärung).
2. **Vorbereitung & Setup-Missionen (Sandbox):** Sprit/Batterien/Ersatzteile besorgen, Crew-Problem lösen (Komplizen rekrutieren ODER Besatzung per manipuliertem Alkohol/falschem Marschbefehl ausschalten) und Korridor freimachen (Minenkarten, Radar-Sabotage, IFF-Codes).
3. **Das Übergabe-Protokoll:** Enges Zeitfenster, exakter Korridor und eindeutiges Erkennungssignal (z. B. Panzerrohr nach hinten gedreht & angehoben, Funk-Kennung). Fehler führen zu feindlichem Beschuss.
4. **Diebstahl & Durchbruch (Finale):** Eskalierende Fahndungsstufe, Zangen-Spannung zwischen eigenen Verfolgern/Drohnen von hinten und Minen/gegnerischen Stellungen von vorn sowie dynamische Komplikationen bei übersprungenen Setups.
5. **Übergabe, Bewertung & Epilog:** Motor abstellen, aussteigen, Waffen ablegen; Auszahlung skaliert mit Zustands-Multiplikator und erbeuteter Elektronik/Codes.

### 6.3 Verzahnung mit Kernsystemen
- **Bestechung:** Schichtpläne, Schlüssel und Sprit ohne Feuergefecht beschaffen.
- **Zivilisten-Ruf:** Sichere Verstecke, saubere Burner-Phones und Schutz vor Denunziation.
- **REW-Störsender:** Schützt beim Durchbruch vor Verfolger-Drohnen, muss aber vor der Übergabe abgeschaltet werden, um das Erkennungs-Funksignal nicht selbst zu blockieren.

---

## 7. Open-World-Kartendesign: Die 5 Zonen & Schlüsselorte

**Leitprinzip:** Sofortige Orientierung ohne Minimap anhand von Architektur, Geräuschkulisse, Fahrzeugtypen, Farbpalette und Gefahrenprofil.

### 7.1 Übersicht der 5 Zonen

| Zone | Kernorte & Landmarks | Hauptgefahren | Typisches Gameplay |
| :--- | :--- | :--- | :--- |
| **1. Hinterland-Metropole (Stil Donezk)** | Plattenbauviertel, schäbige Mafia-Clubs, Spielhallen, Hauptgarnison, Feldlazarett, MP-Straflager („Grube“) | Militärpolizei, Razzien, Mafia-Rivalen, Stromausfälle, seltene Langstreckendrohnen | Bestechung, Geldwäsche, Schwarzmarkt, Offiziers- & Mafia-Missionen |
| **2. Logistik-Gürtel & Dörfer** | „Todesstraße“ (Versorgungsachse voller Wracks, primär KamAZ & Ural), zivile Dörfer, strategische Flussbrücke & Ponton-Überquerung, Depots | Regelmäßige FPV-Drohnen auf Straßen, MP-Checkpoints, LKW-Staus, Zivilisten-Spitzel | Zwangs-LKW-Fahrten, Dieseldiebstahl, Zivilisten-Ruf, Heist-Vorbereitung |
| **3. Überschwemmtes Delta & Küstensektor** | Versunkene Ortschaft (Stil Oleschky), gebrochener Deich/Damm-Sektor, Industriehafen, Küstenradar, Schmuggelbuchten | Offenes Wasser ohne Deckung, Flutwelle (Midgame-Event), Küstenwache, Seeminen, Seedrohnen | Boot-Navigation, Flucht aus der Flutzone, Mafia-Schmuggel, Verstecke im Schilf, Tier-4-Boot-Heist |
| **4. Grauzone & Ruinenstädte** | Vollständig zerstörte Ruinenstadt (Stil Bachmut/Awdijiwka), Industrie-Kokerei & Keller-Labyrinthe, Kriegsgefangenen-Sammelpunkt | Dichte FPV-Patrouillen, Stolperdrähte, Blindgänger, Artillerie, nervöse eigene Trupps | High-Risk-Plündern (zu Fuß/Enduro), Propaganda-Drehs, Kontakte zur Gegenseite |
| **5. Null-Linie (Front / Niemandsland)** | Schlammige Erdgräben mit Anti-Drohnen-Netzen, zerschossene Baumstümpfe, Stacheldraht, verminte Felder, Übergabe-Korridore *(kein regulärer Fahrzeugverkehr!)* | Maximale Drohnendichte, eigene Sperrtrupps, Beschuss von beiden Seiten | Verlegungs-Strafmissionen, Durchbruch beim Technik-Heist, Überlaufen |

### 7.2 Besondere Schlüsselorte & Mechaniken
- **Die „Todesstraße“:** Versorgungsachse voller Wracks und improvisierter Drohnen-Netze; wiederkehrende Zwangs-LKW-Fahrten mit Abzweig-Option.
- **Strategische Flussbrücke & Ponton-Überquerung:** Kompakt skalierte Engstelle mit LKW-Staus, MP-Schikanen und maximalem Stress bei Drohnenalarm.
- **Hinterland-Unterwelt (Donezk-Hub):** Schäbige Neon-Clubs, Spielhallen und Stripclubs als Kontrastprogramm und Geldwäsche-Hub.
- **Einfache Dörfer:** Rückgrat des Zivilisten-Spitzel-Systems.
- **Zwei Gefangenenlager:** Internes MP-Straflager („Grube“) als spielbare Fail-Forward-Konsequenz + Kriegsgefangenen-Sammelpunkt in der Grauzone als Verzahnung zum Überlauf-Pfad.

### 7.3 Dynamisches Welt-Event: „Der Dammbruch“
Die eigene chaotische Militärführung sprengt aus Panik einen Hauptdeich ohne Vorwarnung. Der Spieler erlebt eine Überlebens-Sequenz (Rettung über Dächer, Boot stehlen, moralische Wahl zwischen Zivilisten-Rettung und Plündern verlassener Offizierslager). Danach bleibt das Delta dauerhaft überflutet und eröffnet neue Boots-/Schmuggelrouten.

---

## 8. Hauptfiguren, Gegenspieler & Nebenfiguren

### 8.1 Der Protagonist (Zwei wählbare Start-Hintergründe)
- **Hintergrund A – Der Häftling:** Kleinkrimineller (Kurzschließen, Schlösserknacken, schnellerer Zugang zu Kameraden/Mafia; Nachteil: höhere Start-Bestechungspreise bei Offizieren/MP).
- **Hintergrund B – Der Verschuldete:** Gescheiterter Kleinunternehmer/LKW-Fahrer (Papierkram, Fälschungen, günstigeres Feilschen, Bonus bei LKW-Fahrten; Nachteil: leichtes Opfer für aggressive Kameraden).

### 8.2 Haupt-Gegenspieler
- **Major „Der Buchhalter“ (Kompaniechef):** Eiskalter Manager in Uniform (Schirmmütze & Brille). Führt „Geister-Soldaten“-Listen, verschiebt Diesel, zentraler Ansprechpartner zum Freikaufen von der Sturm-Liste.
- **„Der Kommissar“ (Mafia-Boss & Statthalter):** Ehemaliger 90er-Unterweltboss im Anzug über Schutzweste; kontrolliert Nachtclubs, Altmetall-Schmuggel und beschlagnahmte Immobilien.
- **„Der Aufseher“ (MP-Kommandeur):** Vernarbter, brutaler Leiter der Militärpolizei und des internen Straflagers („Grube“).
- **„Swetlana“ – Die „Schwarze Witwe“:** Ehefrau von Kamerad Tolja; nur über Handy-Videochats und Sprachnachrichten aus der Heimat präsent. Besticht heimlich den Major, um Tolja an die Null-Linie zu schicken und die staatliche Todesprämie zu kassieren.

### 8.3 Nebenfiguren („Strangers & Freaks“ & Alltagskontakte)
- **„Tolja“:** Gutmütiger, realistisch-naiver junger Rekrut aus der Provinz; emotionaler Anker für die Swetlana-Intrige und den Wendepunkt im Offiziers-Pfad.
- **„Doktor“:** Kettenrauchender, zynischer Feldchirurg im Feldlazarett; Schlüsselkontakt für gefälschte Krankmeldungen, „300er“-Ausweg und gefälschte Totenscheine.
- **„Stasik“:** Gefallener Popstar auf Buß-Tour im Glitzeranzug unter übergroßer Schutzweste; Eskorte über die „Todesstraße“ und inszeniertes „Helden-Video“ öffnen den Propaganda-„Held“-Pfad.
- **„Trupp Kim“:** Stoisch disziplinierte, ausschließlich Koreanisch sprechende Auslandstruppe (Kommunikation per Handzeichen, Zeichnungen, kaputter Offline-App). Tauschen abseits von Geld (Smartphones/Batterien gegen Top-Munition, Blitz-Reparaturen, Feuerunterstützung); ein Mitglied kann als extrem fähiger Heist-Komplize gewonnen werden.
- **„Korsar“ (Söldnerführer):** Cholerischer, mediensüchtiger Chef einer Parallel-Armee; Sabotageaufträge gegen reguläre Depots und 48-stündiges Meuterei-Event im Hinterland.
- **„Borya & Kolya“:** Provinz-Plünderer, die unter Drohnengefahr Toiletten, Waschmaschinen und Heizkörper ausbauen; überladene „Schwertransporte“, ruinieren regionalen Zivilisten-Ruf, öffnen aber geschmierte Versand-Routen.
- **„Taktik-Wanja“ (Voenkor / Telegram-Blogger):** Selbstverliebter Militärblogger mit Crowdfunding-Betrug und katastrophaler OpSec (seine Livestreams ziehen feindliche Drohnen/Artillerie an – gezielt als indirekte Waffe nutzbar).
- **„Clara“ (Westliche Propagandistin):** Produziert lächelnde Clips in handverlesenen Straßenzügen für ein westliches Publikum; Spieler fungiert als Fahrer und „Kulissen-Aufräumer“ (Zugang zu Fremdwährung/Krypto und Sonderpassierscheinen).

---

## 9. Ingame-Medien im GTA-Stil (Satire & System-Verzahnung)

**Dissonanz-Regel:** Radio, TV und Smartphone stehen in bitter-komischem Widerspruch zur Realität vor der Windschutzscheibe und greifen direkt in Drohnen-Audio, EM-Signatur, Ruf und Heists ein.

### 9.1 Autoradio (Gameplay-Twist: Zu laute Musik überdeckt das FPV-Drohnensurren)

| Sender | Musik & Programm | System-/Welt-Verzahnung |
| :--- | :--- | :--- |
| **Pobeda FM** | Patriotischer Pathos-Pop, Schlager, schreiende Talk-Moderatoren | Spielt Stasiks Hits; stärkster Kontrast zu Wracks |
| **Blatnoj / Schanson FM** | Knast-Chansons & 90er-Unterwelt-Balladen | Sender der Häftlinge, LKW-Fahrer & Kommissar-Leute |
| **Rost & Beton** | Postsowjetischer Doomer-Post-Punk & Synth-Bässe | Nacht-Soundtrack für Plattenbauten, Delta & Ruinen |
| **Phonk & Hardbass 104.5** | Aggressiver Phonk, Hardbass & Club-Techno | Hinterland-Clubs & Korsars Söldner; Heist-Verfolgungen |
| **Frequenz 149.200 (Geister-Funk)** | Knisternder Militärfunk, Zahlensender, Übergabe-Durchsagen | Gameplay-Nutzen: Frühwarnung vor MP-Kontrollen, Depots & Heist-Zeitfenstern |
| **Pyongyang Melodies** | Verrauschte koreanische Retro-Propagandamusik | Easter Egg in Nähe von „Trupp Kim“ |

*Satirische Werbespots:* Mikrokredit-Haie („SchnellRubel 24“), Hinterland-Autohaus (Witwen-Rabatte), Taktik-Wanjas Spenden-Spot („mindestens 10 % erreichen die Front“).

### 9.2 Echtzeit-Smartphone & „TeleGramm“
Direkt ans **EM-Signatur-System** gekoppelt (pausiert das Spiel nicht). Kanäle: *Taktik-Wanja LIVE* (reagiert dynamisch & leakt Infos), *Clara zeigt die Wahrheit*, *Donezk Basar* (Schwarzmarkt & codierte MP-Warnungen bei hohem Zivilisten-Ruf), *Sprachnachrichten aus der Heimat* (Swetlana / Inkasso) sowie der offizielle News-Ticker (*„Alles verläuft streng nach Plan.“*).

### 9.3 Propaganda-TV & 9.4 Umgebungs-Medien
- **TV-Shows:** *Abend mit dem Schreihals* (Polit-Talkshow), *Wiederaufbau-Chroniken* (Kommissar bei Bushaltestellen-Einweihung vor Altmetall-Raub), *Front-Gala Spezial* (Stasik bei Stromausfall) + dynamische Berichte im Propaganda-„Held“-Pfad.
- **Umgebungs-Medien:** Rekrutierungs-Billboards, krächzende Lautsprecherwagen beim Morgenappell und Plakate der Schattenverwaltung (Switch-Ready auf separaten Layern).

---

## 10. Fahrzeuge, Waffen & Ausrüstung (Mangelwirtschaft & Improvisation)

### 10.1 Fahrzeugklassen

| Fahrzeugklasse | Typische Beispiele | Stärken | Schwächen & System-Verzahnung |
| :--- | :--- | :--- | :--- |
| **Zivile Schrott-Karren** | Lada 2105, UAZ-452 „Buchanka“, Lieferwagen | Unauffällig, leicht reparierbar, guter Stauraum | Null Panzerung; überladen extrem träge |
| **Leichte Speed-Flitzer** | Motocross, Quad, Golfcart / Buggy | Wendig durch Ruinen, schwer für FPVs zu treffen | Fahrer ungeschützt, kaum Stauraum |
| **Mafia- & Offiziers-SUVs** | Schwarzer Geländewagen, gepanzerter Pickup | Schnell, geländegängig, Prestige | Magnet für MP, neidische Kameraden & Drohnen |
| **Logistik-LKW** | **KamAZ-6×6 (Haupt-LKW)**, Ural-4320 | Riesige Ladefläche für Diesel-/Munitionsdiebstahl | Langsam, große Silhouette, Todesfalle im Brückenstau |
| **Militärtechnik** | MT-LB, BMP/BTR, Kampfpanzer (T-72 / T-90) | Panzerung & Feuerkraft; Heist-Ziele (Tier 1–2) | Hoher Spritverbrauch, oft vernachlässigt, Crew-Bedarf |
| **Wasserfahrzeuge** | Schlauchboot, Fischerkahn, Patrouillenboot | Unverzichtbar im Delta & für Tier-4-Boot-Heist | Null Deckung auf offenem Wasser |
| **Luftfahrt (Heist)** | Mi-8, Ka-52 | Ultimatives Tier-3-Fluchtziel („Big Score“) | Nur über Flugplatz-Heist; maximale Luftabwehr-Gefahr |

### 10.2 „Schrott-Customs“ (Improvisiertes Fahrzeug-Tuning)
Drohnen-Käfige („Mangal“ bis Wellblech-„Schildkrötenpanzer“ – fängt 1–2 Treffer ab, erhöht Gewicht & schränkt Sicht ein), montierte REW-Störkuppel (Batterie-Drain & Artillerie-Leuchtfeuer), Schmuggel-Umbauten (doppelter Boden gegen MP-Durchsuchung), überpinselbare Markierungen sowie leichter Zustands-/Sprit-Realismus.

### 10.3 Waffen & Sandbox-Tools
Dienstwaffen-Lotterie (verrostete Standard-AKs mit Ladehemmungen), **Schrotflinten** als wichtigste günstige FPV-Abwehr, Sandbox-Tools (*Bolzenschneider, Brechstange, manipulierter Wodka, falsche Stempel, Wegwerf-Funkgeräte als EM-Köder*) sowie situative schwere Waffen (RPG-7, Minen).

### 10.4 Persönliche Ausrüstung & eigene Drohnen
Schutzwesten mit Korruptions-Twist (teils Pappe/Blech statt Keramik), **Drohnen-Detektor („Piepser“)** inkl. kurzem Abfangen des feindlichen FPV-Videobilds, eigene steuerbare Mavic-/FPV-Drohnen, Kleidungs-/Verkleidungssystem (Uniform / Zivil / Mafia) sowie Rucksack-Limit mit Zwang zu externen Verstecken.

---

## 11. Überlebens-Balance: Verletzungen, Tod, „Grube“ & Speichersystem

### 11.1 Verletzungssystem (3 Zustände)
- **Leicht verletzt:** Blutung, Sichtzittern, sinkende Ausdauer (Korruptions-Twist bei Armee-Verbandszeug vs. echtes Tourniquet).
- **Schwer verletzt („300er“):** Hinken, kein Sprint, unruhiges Zielen; vollständige Heilung nur im Feldlazarett oder über teure Schwarzmarkt-Chirurgie (Basis für den „300er“-Ausweg).
- **Kritisch / Bewusstlos:** Triggert das 3-Stufen-Niederlagensystem.

### 11.2 3-Stufen-Fail-Forward-System

| Stufe | Auslöser | Konsequenz |
| :--- | :--- | :--- |
| **Stufe 1: „300er“ (Lazarett)** | Außer Gefecht in Hinterland/Grauzone (Schuss, Unfall, Streif-Splitter) | Aufwachen 1–2 Tage später beim Doktor; gesamter Rucksack-Loot geplündert; Schulden beim Doktor; Verlegungs-Timer weitergelaufen. |
| **Stufe 2: „Verhaftet“ („Grube“)** | Festnahme durch MP (z. B. Zivilkleidung am Checkpoint) | Spielbares MP-Straflager unter „Der Aufseher“; Körperausrüstung weg; Ausweg per Freikauf, Verrat, Drecksarbeit oder Ausbruch. |
| **Stufe 3: „Cargo 200“ (Tod)** | Direkter FPV-Volltreffer, Mine, Artillerie, Ertrinken, Sperrtrupps | Satirischer Stempel-Screen (*„Vermisst gemeldet – Keine Prämie“*) + letzter Speicherpunkt bzw. Hardcore-Nachfolger. |

### 11.3 Ablauf des Verlegungs-Timers: „Fleischwolf“-Strafmission
Kein automatisches Game Over, sondern spielbare Extrem-Mission an der Null-Linie mit drei Auswegen: (1) Nachts überleben & zurückschleichen, (2) Tier-0-Not-Überlaufen oder (3) Erkennungsmarken-Tausch („Geist“-Pfad).

### 11.4 Speichersystem & Hardcore-Modus
- **Standard („Donbass Drift“):** Auto-Save bei Appell, Lazarett/Grube, Missionen, Verstecken; manuelles Speichern nur in sicheren Verstecken/Schlafplätzen.
- **Hardcore („Echter K.O.N.T.R.A.K.T.N.I.K.“):** Ironman-Stand; bei „Cargo 200“ optionales Weiterspielen als neuer Rekrut in derselben Welt (Ruf auf 0, aber alte Verstecke und das Wrack des Vorgängers bleiben erhalten).

---

## 12. Setting-Strategie: Zweistufiges Modell (Prototyp vs. Release)

Entwicklung des Prototyps & Vertical Slice in **Variante 0 (Realer Donbas)** mit voller technischer **Switch-Readiness** für den optionalen Umstieg auf **Variante 1 („Der GTA-Spiegel“)** vor Release.

| Bereich | Variante 0 (Prototyp / Real) | Variante 1 (Release-Option / GTA-Spiegel) |
| :--- | :--- | :--- |
| **Titel** | Donbass Drift | Ugolbas Drift / Cargo 500 / K.O.N.T.R.A.K.T.N.I.K. |
| **Großmacht / Nachbarland** | Russland / Ukraine | Severija (Nord-Föderation) / Valynien |
| **Konfliktregion** | Donbas | Ugolbas (oder Krasnobas) |
| **Zone 1 / 2 / 3 / 4** | Donezk / Südliche Todesstraße / Oleschky-Delta / Bachmut-Awdijiwka | Schachtjorsk-Grad / Wostok-Trasse / Plawni-Delta / Koksowka |
| **Auslandstruppe** | Nordkoreaner („Trupp Kim“) | Koryo („Trupp Kim“) |

**3 Regeln ab Tag 1:** (1) Entkoppelte String-Tables, (2) austauschbare Decal-/Textur-Layer, (3) finale Sprachaufnahmen erst nach Go/No-Go-Entscheidung 0 vs. 1.

---

## 13. Art Direction, Grafikstil & UI/UX-Konzept (Upgrade-Pfad B → A)

- **Startstil (Variante B – „Ostblock-Retro-Grit“):** Stilisiertes Mid-Poly-3D, raue malerische Texturen, harte Schatten, dezentes VHS-/Bodycam-Korn, 2D-Dialogporträts und vergilbte Stempel-UI (*#EAD6B5, #C02828, #4B543B, #7A4228, #43525D, #16181B*).
- **Upgrade-Ziel (Variante A – „Ostblock-Realismus“):** Semi-realistischer AA-Look (GTA IV / S.T.A.L.K.E.R. 2) als geschlossener Produktionsschritt bei entsprechender Finanzierung.
- **Hybrid-UI/UX:** Minimal-HUD + Echtzeit-Smartphone + physischer „Piepser“ (*aus A*) kombiniert mit Bürokratie-Stempeln & 2D-Dialogporträts (*aus B*).
- **4 Produktionsregeln ab Tag 1:** (1) Reale 1:1-Proportionen & Standard-Humanoid-Rigs, (2) moderne PBR-Engine (UE5) mit austauschbarem Stil-Aufsatz/Post-Processing, (3) modulares 4×4m-Kitbashing, (4) kein „Halb-Realismus-Niemandsland“.
- **Grafische Artefakte:** 24 freigegebene Konzeptgrafiken in 6 Kategorien (siehe `art/CONCEPT_ART_PORTFOLIO.md`).

---

## 14. Vertical Slice & Prototyp-Konzept (Vorproduktion)

**Ziel:** 20–30 Minuten spielbare Demo in **Unreal Engine 5** (Variante 0 + Switch-Readiness, Grafikstil Variante B) auf einer kompakten **1 × 1 km Mini-Testzone („Der Korridor“)**.

### 14.1 Die 3 Sektoren von „Der Korridor“
1. **Garnisons-Vorposten (Start):** Baracke + Einsatzliste, Büro Major „Der Buchhalter“, Dieseltank-Depot, Feldlazarett-Container („Doktor“), bewachtes Tor.
2. **600m-„Todesstraße“ & Zivil-Dorf:** Wracks, MP-Kontrollpunkt, 5–6 begehbare Dorfhäuser (Spitzel-/Ruf-System), Hinterhof-Garage („Schrott-Customs“ light), Keller-Versteck.
3. **Rand der Grauzone:** Drei Industrieruinen mit FPV-Drohnen, wertvoller Beute und einem halb leeren Schützenpanzer (BMP) samt Übergabe-Korridor als Demo-Finale.

### 14.2 Scope-Abgrenzung (Must-Have vs. Zurückgestellt)
- **In-Scope (Vertical Slice):** 3-Tage-Verlegungs-Timer, Morgenappell mit Stempel-UI, Major & Doktor inkl. Gier-Spirale, Dorf-Spitzel-Trigger, 1 Zwangs-LKW-Fahrt mit Abzweig-Option, UAZ „Buchanka“ + KamAZ/Ural + stationärer BMP (1 Drohnenkäfig-Upgrade), 1 Aufklärungs- & 1 FPV-Drohne (3D-Surren, EM-Signatur, REW-Störsender), AK + Doppelflinte, 3–4 2D-Porträts, Echtzeit-Smartphone („TeleGramm“ + Offline-Karte), 1 Radiosender (Audio-Twist), 2 Demo-Abschlüsse (Freikaufen ODER Mini-BMP-Heist), Fail-Forward „300er“ & „GRUZ 200“-Screen.
- **Out-of-Scope (Erst Vollproduktion):** Alle 5 Großzonen, Dammbruch-Event, Boote/Helikopter, alle 8 Endgame-Pfade, alle 6 Radiosender, TV-Shows, Voll-Vertonung, Variante-A-High-Poly-Pass.

### 14.3 18-Wochen-Meilensteinplan (4 Gates)
- **M1 (Woche 1–4) – Greybox & „Drive & Survive“:** 1×1-km-Blockout, Third-Person-Controller, Buchanka-/LKW-Fahrphysik (Chaos Vehicles), erste FPV-Drohne mit 3D-Surren & Deckung.
- **M2 (Woche 5–9) – Der Korruptions-Loop:** 3-Tage-Timer, Morgenappell-Stempel-UI, Bestechung (Major & Doktor) inkl. Gier-Spirale, Dorf-Spitzel-Ruf, Inventar/Versteck, „300er“-Lazarett-Spawn.
- **M3 (Woche 10–14) – Look, Satire & Mini-Heist:** Variante-B-Art-Pass, 2D-Porträts, Echtzeit-Smartphone, 1 Radiosender, Schrotflinte & REW-Störsender, spielbarer Mini-BMP-Durchbruch.
- **M4 (Woche 15–18) – Playtest, Switch-Test & Pitch:** Externer Playtest (15–20 Tester), Balancing, Funktionstest Setting-Switch (0 ↔ 1), 90s-Trailer & Pitch-Deck.

---

## 15. Projektstatus & Operativer Start

Alle strategischen Kernentscheidungen (Balance, 5 Zonen, Setting-Switch 0→1, Grafik-Upgrade B→A, Vertical-Slice-Scope) sind geklärt. Der operative Fokus liegt ab sofort auf **Meilenstein 1** in Unreal Engine 5 (siehe `docs/BACKLOG_VERTICAL_SLICE.md`).
