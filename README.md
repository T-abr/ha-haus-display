# Haus Display 0.15.2

ESPHome-Firmware für kleine Wanddisplays, die als **Client der [Haus Visualisierung](https://github.com/T-abr/ha-haus-visualisierung)**
laufen. Das Display sieht aus wie die Visualisierung im Design „Dunkel“ (Farben, Schrift Geist, Material Design Icons) und zeigt
Uhr, Wetter mit Stundenverlauf und PV-Prognose, Hausmodus, Energie, Raumklima, Müll und Termine, Meldungen, „Was war
los?“ und den Gute-Nacht-Check.

**Was wo liegt**

| Teil | Repository |
|---|---|
| Einrichten (Flashen aus dem Browser, WLAN, Übernehmen, Zuordnen) und Einstellungen (Seiten, Kacheln, Helligkeit) im Panel unter Einstellungen → Displays | ha-haus-visualisierung |
| Inhalte rechnen und ans Gerät schicken (API-Aktion `haus_daten`), Tipps ausführen (`haus_visualisierung.display_tap`) | ha-haus-visualisierung |
| Fertige Firmware zum Flashen als GitHub-Release (baut die CI); die Integration lädt sie selbst von dort | ha-haus-display |
| Schnittstelle: [DISPLAY_PROTOKOLL.md](https://github.com/T-abr/ha-haus-visualisierung/blob/main/DISPLAY_PROTOKOLL.md) | ha-haus-visualisierung |
| Anzeige und Bedienung auf dem Gerät (dieses Repository) | ha-haus-display |

Die Firmware rechnet nichts selbst. Neue Kacheln oder andere Texte kommen daher meist nur mit einem Update der
Integration; neu flashen ist nur bei neuen Bausteinen der Oberfläche nötig.

## Kompatibilität

| ha-haus-display | Protokoll | Haus Visualisierung |
|---|---|---|
| haus-nspanel 0.1.0 | 1 (NSPanel EU als Alarm-Panel, eigene Firmware `haus-nspanel.yaml`: Bereich `panel`, Ziele `np:*`; siehe `nspanel/README.md`) | ab der nächsten Version |
| 0.16.x | 1 (Design „Dunkel“, Startseite mit Kacheln oder Reglern, Raumseite mit Säulen, Solltemperatur am Drehregler, Seite „Laden“, Auto im Energiefluss; Bereiche `raum`, `thermostat`, `laden`, Felder `start` in `einstellungen`, `an` in `kacheln`, `jetzt`/`tag`/`auto` in `energie`, `i`/`s`/`z` in `klima`, `lueftung` in `kopf`, Ziele `raum:*`, `wert:raum:*`, `thermo:*`, `soll:*`, `laden:*`; mit älterer Integration bleiben die neuen Teile ausgeblendet) | ab der nächsten Version |
| 0.15.1 | 1 (Musik: großes Cover in der Farbe des Covers, Fortschritt, Lautstärke − / +, Blätter mit Favoriten und Playern samt Gruppen; Felder `pos`, `dur`, `farbe`, `pl`, Ziele `musik:wahl`/`leiser`/`lauter`) | ab 5.2.0 |
| 0.14.x | 1 (Dock wie am Handy: 3–5 feste Plätze, übrige Seiten unter „Mehr“, `dock_n`/`dock` in `einstellungen`) | ab 4.5.0 |
| 0.13.x | 1 (Seite „Musik“ mit Cover, Steuerung, Lautstärke und Favoriten, Bereich `musik`; Kachel `musik`; Lautstärke per langem Tippen, `wa: "vol"`) | ab 4.4.0 |
| 0.12.x | 1 (Seite „Termine“ heißt „Heute“, oben rechts das Wetter des Tages: Symbol, Temperatur, Tief/Hoch, Regen) | ab 3.6.0 |
| 0.12.x | 1 (CO₂-Ampel oben rechts auf der Raumseite, Feld `l` in `eigene`) | ab 4.2.0 |
| 0.12.x | 1 (alles antippbar mit Detailansicht und Statistik, Bereich `detail`; Seite „Einkauf“, Bereich `einkauf`; CO₂-Punkt je Raum auf Klima; nach 2 min zurück zur Startseite) | ab 4.2.0 |
| 0.11.x | 1 (Seite „Wetter“ mit Temperatur, Regen und PV-Prognose, „Was war los?“ auf der Seite Haus; als GitHub-Release, lädt die Integration selbst) | ab 3.0.0 |
| 0.10.x | 1 (Seite „Termine“, Tipp auf die Termin-Kachel öffnet sie; einzeilige Texte kürzen statt umbrechen) | ab 2.9.0 |
| 0.9.x | 1 (Wecken über Bewegungsmelder, Popups für kurze Meldungen) | ab 2.4.0 |
| 0.8.x | 1 (Alarm-Vollbild mit Quittieren und 1 h stumm) | ab 1.22.0 |
| 0.7.x | 1 (PIN-Tastenfeld) | ab 1.20.0 |
| 0.6.x | 1 (Stellen per langem Tippen, Rückmeldung, Wischen, Verbindungsanzeige; 0.6.1 Diagnose-Sensoren, schlanker) | ab 1.18.0 |
| 0.5.x | 1 (Klingel-Overlay) | ab 1.16.0 |
| 0.4.x | 1 (eigene Seiten, Bildschirmschoner, farbige Werte, Kacheln antippbar) | ab 1.15.0 |
| 0.3.x | 1 (Push, Update über das Netz, Schlüssel je Gerät) | ab 1.14.0 |
| 0.2.x | 1 (Daten per Push) | ab 1.13.0 |
| 0.1.x | 1 (Abo von `sensor.haus_display_<kennung>`) | ab 1.12.0 |

Passt das Protokoll nicht, zeigt das Display „Protokoll x statt y: Firmware/Haus Visualisierung aktualisieren“.
Ohne WLAN oder solange das Gerät keinem Display zugeordnet ist, steht das mit dem Gerätenamen auf dem Bildschirm.

## Hardware

| Gerät | Status |
|---|---|
| **Guition ESP32-S3-4848S040** (4", 480 × 480, GT911-Touch, 86er-Unterputzdose) | unterstützt: `geraete/guition-4848s040.yaml` |
| Waveshare ESP32-S3-Touch-LCD-4 (480 × 480) | geplant (eigene Gerätedatei mit `mipi_rgb`-Modell `WAVESHARE-4-480X480`) |

Eine Gerätedatei stellt `display: haus_tft`, `touchscreen: haus_touch` und `light: haus_licht` bereit; die Oberfläche
(`haus-display/basis.yaml` mit ihren Teilen) ist für alle 480 × 480-Geräte gleich.

## Einrichten

Alles geht in der Haus Visualisierung (ab 1.13.0) unter Einstellungen → **Displays** → „Neues Gerät einrichten“:

1. **Flashen**: Gerät per USB an den Rechner, „Firmware installieren“, Port wählen. Das geht nur in **Chrome oder Edge
   am Desktop** und nur, wenn Home Assistant über **HTTPS** geöffnet ist (Web Serial). Sonst bietet die Seite die
   Firmware zum Herunterladen an, flashen dann z. B. mit [ESPHome Web](https://web.esphome.io).
2. **WLAN**: fragt der Flash-Dialog direkt ab (Improv). Ohne Browser-Flashen: mit dem Hotspot `haus-display-xxxxxx`
   des Geräts verbinden und das WLAN dort eintragen.
3. **Übernehmen**: Home Assistant findet das Gerät im Netz; „Übernehmen“ fügt es zu ESPHome hinzu und erlaubt ihm,
   Aktionen auszuführen (nötig für Tipps wie Gute Nacht und Hausmodus).
4. **Zuordnen**: einem vorhandenen Display zuordnen oder daraus ein neues anlegen. Die Inhalte kommen sofort.

Die Firmware ist für alle Displays gleich (Gerätename mit MAC-Endung, kein WLAN und keine Kennung eingebaut), daher
gibt es nichts anzupassen. Wer lieber selbst baut: `haus-display.yaml` mit ESPHome (ab 2025.7, getestet mit 2026.11)
kompilieren; die Ordner `geraete/` und `haus-display/` gehören dazu.

**Sicherheit**: Die API ist verschlüsselt, aber ohne eingebauten Schlüssel. Beim Übernehmen erzeugt Home Assistant
einen eigenen Schlüssel je Gerät und legt ihn auf dem Gerät ab (ab 0.3.0, braucht ein aktuelles Home Assistant).
Danach kann nur Home Assistant das Display steuern und Updates anstoßen. Ein ESPHome-OTA ohne Passwort gibt es
nicht mehr; Updates kommen über die Haus Visualisierung oder per USB. Zurücksetzen auf Werkszustand (per USB neu
flashen mit „Gerät löschen“) entfernt den Schlüssel.

## Updates

Ab 0.3.0 kommen neue Firmware-Versionen über das Netz: Die Haus Visualisierung bringt die Firmware mit, zeigt je
Display eine Update-Entität („Firmware Haus Display …“) und im Reiter Displays „Update installieren“. Das Gerät lädt
die Datei dann selbst von Home Assistant (API-Aktion `haus_update`, Prüfung per MD5) und startet neu; auf dem
Bildschirm steht der Fortschritt. Von 0.2.x auf 0.3.0 geht es einmalig noch per USB (Assistent „Firmware
installieren“), weil 0.2.x die Aktion noch nicht kennt.

## Bedienung

- **Dock** (ab 0.14.0): wie am Handy 3–5 feste Plätze (Anzahl und Seite je Platz in der Haus Visualisierung unter
  Einstellungen → Geräte → Wanddisplays), alle übrigen Seiten öffnet „Mehr“ als Raster über dem Dock. Passen alle Seiten
  (höchstens eine mehr als feste Plätze), gibt es kein „Mehr“. Wischen blättert weiter durch alle eingeschalteten Seiten.
  Ab 0.16.0 stehen im Dock nur Symbole, die offene Seite ist weiß; „Bildschirm ausruhen“ im Blatt „Mehr“ startet den
  Bildschirmschoner (nur wenn er eingeschaltet ist und höchstens sechs Seiten im Blatt stehen).
- **Start**: Uhr und Datum (Tipp → Seite Heute), Wetter (heute und morgen), Hausmodus (Tipp → Seite Haus), bis zu vier
  Kacheln (Tipp schaltet Entitäten bzw. öffnet Energie, Klima oder Haus, sonst die Detailansicht), darunter die
  Hinweiszeile (Alarm, abends „Gute Nacht – 3 Punkte offen“ mit „Prüfen“, Meldung oder fertiges Gerät; die ganze Zeile
  ist antippbar). Ab 0.16.0 je Display wählbar: statt der Kacheln **Regler im Raum** (bis zu drei Lichter oder Rollos als
  Säulen, daneben Solar und Raumtemperatur; braucht einen zugeordneten Raum). Eingeschaltetes Licht färbt seine Kachel.
- **Raum** (ab 0.16.0, mit zugeordnetem Raum): bis zu vier Säulen für Licht und Rollo (ziehen stellt, gilt beim Loslassen,
  Tipp schaltet), darunter Klima, Szene und „Alles aus“, oben rechts die CO₂-Ampel.
- **Solltemperatur** (ab 0.16.0): Tipp auf einen Raum mit Thermostat (Klima, Raum oder Startseite) öffnet den Drehregler;
  ziehen oder − / + stellt. Daneben Feuchte, CO₂, Vorlauf und Lüftung, soweit vorhanden.
- **Laden** (ab 0.16.0, in den Einstellungen als Seite einschaltbar): Ladestand und Ziel, Ladeleistung, Abfahrt, Strompreis der
  nächsten Stunden mit Ladezeit, Modus der Wallbox (evcc), geladene Energie mit Sonnenanteil.
- **Detailansicht** (ab 0.12.0): Fast alles lässt sich antippen und öffnet eine Karte über der Seite mit großem Wert,
  Säulen der letzten 24 Stunden (bzw. Tage), drei Kennzahlen und bis zu zwei Knöpfen: PV, Netz, Akku und Haus
  (Verlauf, heute, Prognose, Grundlast), Kennzahlen der Energie-Seite (Rückblick der letzten 14 Tage, Monat gegen
  Vormonat; Strompreis der nächsten 24 Stunden mit der günstigsten Stunde), ein Raum (Temperatur, Feuchte, CO₂,
  „Lüftung intensiv“), die Kurven der Seite Wetter (nächste Tage bzw. PV-Prognose für morgen), Meldungen
  („Quittieren“, „1 h stumm“), fertige Geräte, „Was war los?“, Termine (Uhrzeit, Ort, Notiz) und Kacheln mit Sensoren
  (auch auf eigenen Seiten). Die Integration holt die Werte erst beim Antippen; X, ein Seitenwechsel oder 3 Minuten
  ohne Berührung schließen die Karte.
- **Gute Nacht**: offene Punkte mit Knopf je Punkt, „Alles schließen“, „Nacht einschalten“ bzw. „Trotzdem Nacht“.
- **Energie**: Fluss PV, Netz, Akku, Haus und Auto (ab 0.16.0, mit Wallbox); erzeugt und verbraucht heute, Preis jetzt,
  oben rechts die Autarkie.
- **Klima**: bis zu acht Räume mit Temperatur und Feuchte (gelb bei Schimmelrisiko), ab 0.16.0 mit Balken und Strich für
  die Solltemperatur (blau kühler, grün passt, orange wärmer), davor ein Punkt in der Farbe der
  CO₂-Ampel, wenn der Raum einen Fühler hat (ab 0.12.0).
- **Einkauf** (ab 0.12.0, in den Einstellungen als Seite einschaltbar): offene Einträge der Einkaufsliste der Haus
  Visualisierung; ein Tipp hakt den Eintrag ab. Im Dock steht sie nach „Heute“.
- **Musik** (ab 0.13.0, in den Einstellungen als Seite einschaltbar; ab 0.15.1 neu gestaltet): oben Player und Raum,
  ein Tipp darauf öffnet ein Blatt mit allen Playern samt Music-Assistant-Gruppen, daneben die Lautstärke und ★ (Blatt mit
  bis zu acht Favoriten, Music Assistant oder eigene aus der Integration). In der Mitte das Cover (220 × 220, lädt nur,
  solange die Seite offen ist), darunter Titel, Künstler, Fortschritt mit Zeiten und − ⏮ ⏯ ⏭ + für Lautstärke und
  Titel. Play-Knopf, Balken und Symbol nehmen die Farbe des Covers an (berechnet die Integration). Die Kachel „Musik“ und Mediaplayer-Kacheln schalten
  Play/Pause, langer Tipp stellt die Lautstärke. Im Dock steht sie nach „Einkauf“.
- **Heute** (ab 0.10.0 als „Termine“, ab 0.12.0 „Heute“; in den Einstellungen als Seite einschaltbar): oben rechts das
  Wetter des Tages (Symbol, Temperatur jetzt, Tief und Hoch, Regen bis Mitternacht), darunter heute und morgen mit
  Uhrzeit bzw. „ganztags“, Titel und Kalender, je Kalender in seiner Farbe; Müllabfuhr in der Farbe der Tonne. Die
  Kachel „Müll und Termine“ öffnet die Seite. Im Dock steht sie nach „Haus“.
- **Haus**: Hausmodus umschalten (vor Nacht/Abwesend erst der Gute-Nacht-Check), Meldungen, fertige Geräte.
- **Eigene Seiten**: bis zu drei, je bis zu sechs Entitäten mit Name und Symbol (in der Haus Visualisierung unter
  Einstellungen → Displays); Tipp schaltet bzw. löst aus.
  Hat das Display einen Raum, ist die erste davon die Raumseite (ab 0.16.0 mit Säulen, siehe „Raum“;
  ohne Licht und Rollo oder mit älterer Integration Kacheln: Raumklima, Hausmodus, Szenen, Licht, Rollos), von der
  Integration zusammengestellt. Hat der Raum einen CO₂-Fühler, steht oben rechts die CO₂-Ampel (Symbol und Wert in
  Grün, Gelb oder Rot, Schwellen aus der Luftqualität der Integration; ab 0.12.0).
- **Popups** (ab 0.9.0, je Display abschaltbar): kurze Meldungen wie „Waschmaschine fertig“ oder neue Warnungen als
  kleine Karte über dem Dock mit „OK“; weitere warten dahinter. Liegt über Seiten und Schoner, unter Alarm, Klingel
  und PIN, und weckt das Display (außer im Hausmodus „Nacht“).
- **Bildschirmschoner** (in den Einstellungen einschaltbar): nach der eingestellten Zeit ohne Berührung große Uhr,
  Wetter, PV, Hausmodus, Müll und Termine, fertige Geräte und Meldungen, gedimmt; Tippen weckt.
- **Bedienung**: Tipp auf eine schaltbare Kachel zeigt sofort „…“, bis der neue Zustand kommt. Langer Druck auf ein
  dimmbares Licht oder ein Rollo mit Position öffnet einen Regler (Helligkeit bzw. Position, gilt beim Loslassen).
  Wischen nach links/rechts wechselt die Seite (ab 0.16.0 ohne dabei die Kachel darunter auszulösen). Ohne Verbindung zu Home Assistant steht oben „Offline“. Nach 2 Minuten
  ohne Berührung geht das Display zurück zur Startseite (ab 0.12.0).
- **Klingel** (wie das Overlay am Wandpanel, je Display abschaltbar): Kamerabild (Standbild alle 3 s, von Home
  Assistant verkleinert), Kamera und Uhrzeit, „Tür öffnen“ (zweimal tippen) und „schließt in … s“; weckt das Display
  hell, auch aus dem Schoner und nachts. Tipp daneben oder „Schließen“ schließt es an diesem Display.
- **PIN** (wenn in der Haus Visualisierung unter Einstellungen → PIN eingerichtet): Geschützte Aktionen (Tür öffnen,
  verriegeltes Schloss, Alarm aus, Abwesend/Urlaub) öffnen ein Tastenfeld über allem, auch über der Klingel. Die
  Integration prüft die PIN und führt die Aktion dann aus; danach ist das Display 30 s entsperrt. Die Eingabe geht mit
  einem Einmalschlüssel verschleiert an Home Assistant. Das X bricht ab.
- **Helligkeit**: Tag/Nacht aus den Einstellungen (Nacht im Hausmodus „Nacht“, 0 = aus). Berühren macht 30 s hell,
  eine neue Alarm-Meldung ebenfalls (abschaltbar). Mit Bewegungsmelder (ab 0.9.0, in der Integration je Display
  gewählt) wird das Display hell und verlässt den Schoner, sobald jemand in den Raum kommt.
- **Drehung**: Auswahl „Drehung“ am Gerät in Home Assistant (Kategorie Konfiguration): 0°, 90° im oder gegen den
  Uhrzeigersinn, 180°. Wird im Gerät gespeichert und gilt sofort, Tippen und Wischen drehen mit.

## Diagnose

Jedes Display meldet in Home Assistant (Kategorie Diagnose, einmal pro Minute) **Speicher frei**,
**Größter freier Block**, **PSRAM frei** und **Loop-Zeit**. Sinkt der größte freie Block deutlich oder steigt die
Loop-Zeit dauerhaft über etwa 30 ms, wird das Display eng. Das Log steht auf INFO; zum Kalibrieren des Touch
(Rohwerte) `logger: level: VERBOSE` setzen und neu bauen.

## Aufbau

| Datei | Inhalt |
|---|---|
| `haus-display.yaml` | Firmware für alle Displays (Name mit MAC-Endung, Improv, Hotspot, API mit Schlüssel von Home Assistant) |
| `geraete/guition-4848s040.yaml` | Pins, Bildschirm, Touch, Hintergrundlicht |
| `haus-display/basis.yaml` | Oberfläche: bindet die Teile unten als ESPHome-Pakete ein (Reihenfolge = Reihenfolge der Seiten) |
| `haus-display/grundlagen.yaml` | Start (Widgets an `haus_display.h` melden), Update über das Netz (`haus_update`), Uhrzeit |
| `haus-display/api.yaml` | API-Aktionen `haus_daten`/`haus_update`, Verbindungsaufbau |
| `haus-display/schriften.yaml` | Schrift Geist (15, 17, 22, 34, Solltemperatur 64, Uhr 84 und 144; die drei großen nur mit Ziffern) und MDI-Symbole 22, 26 (Glyphen schreibt `tools/icons.py`) und 88 (nur Alarm, von Hand) |
| `haus-display/skripte.yaml` | Skripte: Tippen (Dienstaufruf), Helligkeit, Wecken, Seiten, Klingel, Protokollprüfung |
| `haus-display/ablauf.yaml`, `diagnose.yaml` | Intervalle (Uhr, Verbindung, Schoner) und Wecken per Touch; Diagnose-Sensoren |
| `haus-display/drehung.yaml` | Auswahl „Drehung“ (0/90/180/270°) |
| `haus-display/bilder.yaml` | Klingel-Standbild und Cover |
| `haus-display/oberflaeche/` | LVGL-Grundlage und Stile (`stile.yaml`, auch die Schriftstile `text_*`, `neben_*`, `wert_*`, `titel_*`, `symbol_*` für Labels), obere Ebene: `dock` (feste Plätze und Blatt „Mehr“), `schoner`, `detail` (Detailansicht), `thermostat` (Drehregler), `popup` (kurze Meldungen), `alarm` (Vollbild), `klingel`, `einblendungen` (Regler, Offline, Meldung), `pin` (Tastenfeld) |
| `haus-display/seiten/` | Je Seite eine Datei: `start`, `gute_nacht`, `energie`, `laden`, `wetter`, `klima`, `haus`, `termine`, `einkauf`, `musik`, `eigen_0`–`eigen_2` |
| `haus-display/haus_display.h` | Zeichnen: JSON aus den Attributen auf die Widgets, Icon-Tabelle, Protokollversion |
| `tools/icons.py`, `tools/icons.txt` | Symbolvorrat der Firmware aus der MDI-Schrift erzeugen |
| `tools/manifest.py`, `.github/workflows/build.yml` | CI baut die Firmware; per Knopf als GitHub-Release mit `manifest.json` (ESP Web Tools) und `firmware.json` (Protokoll, Prüfsummen) |
| `haus-nspanel.yaml`, `nspanel/` | Eigene Firmware für das Sonoff NSPanel EU als Alarm-Panel: `geraet.yaml` (Pins, Relais, Summer, Tasten, Temperatur, Nextion), `panel.yaml` (API, Töne, Helligkeit), `nspanel.h` (Zeichnen, Countdown, Töne), `alarm.tft` (Oberfläche); Anleitung `nspanel/README.md` |
| `haus-display/materialdesignicons-webfont.ttf` | Material Design Icons 7.4.47 (Lizenz: `materialdesignicons-LICENSE.txt`) |

Neue Icons: Namen in `tools/icons.txt` eintragen, dann `pip install fonttools && python3 tools/icons.py` (schreibt
`ICONS` in `haus_display.h` und die Glyphen beider MDI-Schriften in `schriften.yaml`). Dieselbe Liste steht als
`DISPLAY_ICONS` in `display.py` der Integration, die nur diese Symbole schickt und zur Auswahl anbietet.

## Prüfen und veröffentlichen

`esphome config haus-display.yaml` prüft die Konfiguration, `esphome compile haus-display.yaml` baut die Firmware ohne
Gerät. Bei jedem Push auf `main` und an Pull Requests baut die CI nur (Prüfung, Artefakt zum Herunterladen);
auf `main` entfällt der Bau, wenn genau dieser Code schon am Pull Request grün war (`.github/lauf_noetig.sh`). Für eine
neue Firmware-Version Actions → „Firmware bauen“ → „Run workflow“ mit Versionssprung patch/minor/major: der Workflow
zählt die Version hoch (`tools/version.py`, auch die Überschrift hier), bringt sie per eigenem Pull Request auf `main`, baut und
veröffentlicht das Release `vX.Y.Z` mit `haus-display.factory.bin`, `haus-display.ota.bin`, `manifest.json`,
`version.txt` und `firmware.json` (Version, Protokoll aus `hd::PROTOKOLL`, Größe und SHA-256 je Datei). „keiner“
veröffentlicht die vorhandene Version, falls es sie noch nicht als Release gibt.

`main` ist per Ruleset geschützt (nur Pull Requests, 0 Freigaben, Bypass Repository admin). Damit der Workflow seinen
Versions-PR anlegen und mergen darf: Settings → Actions → General → Workflow permissions „Read and write“ und
„Allow GitHub Actions to create and approve pull requests“.

Die NSPanel-Firmware (`haus-nspanel.yaml`) hat einen eigenen Workflow „NSPanel bauen“ mit eigener Version (in
`haus-nspanel.yaml`, `tools/version.py --nspanel`) und eigenen Releases `nspanel-vX.Y.Z` (zusätzlich mit `alarm.tft`,
nicht als „Latest“ markiert). Die Haus Visualisierung hält die beiden Firmwares anhand des Tags auseinander.

Die Haus Visualisierung (ab 3.0.0) fragt die Releases regelmäßig und per Knopf ab, ohne Token (dieses Repository ist
öffentlich), nimmt das neueste Release mit passendem Protokoll, prüft die Prüfsummen und hält die Datei zwischen. Bis
Firmware 0.10.0 lag sie der Integration bei (Zweig `firmware`, entfällt).

## Lizenz

Der Code dieses Repositorys steht unter der [MIT-Lizenz](LICENSE). Die gebaute Firmware enthält außerdem
[ESPHome](https://github.com/esphome/esphome) (C++-Teil unter GPLv3, Quellcode öffentlich), LVGL (MIT) und die Material
Design Icons (Lizenz in `haus-display/materialdesignicons-LICENSE.txt`).
