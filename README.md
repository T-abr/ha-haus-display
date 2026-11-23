# Haus Display 0.1.0

ESPHome-Firmware für kleine Wanddisplays, die als **Client der [Haus Visualisierung](https://github.com/T-abr/ha-haus-visualisierung)**
laufen. Das Display sieht aus wie die Visualisierung (Farben, Roboto, Material Design Icons, Glas-Kacheln) und zeigt
Uhr, Wetter, Hausmodus, Energie, Raumklima, Müll und Termine, Meldungen und den Gute-Nacht-Check.

**Was wo liegt**

| Teil | Repository |
|---|---|
| Einstellungen (Seiten, Kacheln, Helligkeit) im Panel unter Einstellungen → Displays | ha-haus-visualisierung |
| Inhalte rechnen (`sensor.haus_display_<kennung>`) und Tipps ausführen (`haus_visualisierung.display_tap`) | ha-haus-visualisierung |
| Schnittstelle: [DISPLAY_PROTOKOLL.md](https://github.com/T-abr/ha-haus-visualisierung/blob/main/DISPLAY_PROTOKOLL.md) | ha-haus-visualisierung |
| Anzeige und Bedienung auf dem Gerät (dieses Repository) | ha-haus-display |

Die Firmware rechnet nichts selbst. Neue Kacheln oder andere Texte kommen daher meist nur mit einem Update der
Integration; neu flashen ist nur bei neuen Bausteinen der Oberfläche nötig.

## Kompatibilität

| ha-haus-display | Protokoll | Haus Visualisierung |
|---|---|---|
| 0.1.x | 1 | ab 1.12.0 |

Passt das Protokoll nicht, zeigt das Display „Protokoll x statt y: Firmware/Haus Visualisierung aktualisieren“.
Ist das Display in der Visualisierung nicht eingerichtet, steht das ebenfalls auf dem Bildschirm.

## Hardware

| Gerät | Status |
|---|---|
| **Guition ESP32-S3-4848S040** (4", 480 × 480, GT911-Touch, 86er-Unterputzdose) | unterstützt: `geraete/guition-4848s040.yaml` |
| Waveshare ESP32-S3-Touch-LCD-4 (480 × 480) | geplant (eigene Gerätedatei mit `mipi_rgb`-Modell `WAVESHARE-4-480X480`) |

Eine Gerätedatei stellt `display: haus_tft`, `touchscreen: haus_touch` und `light: haus_licht` bereit; die Oberfläche
(`haus-display/basis.yaml`) ist für alle 480 × 480-Geräte gleich.

## Einrichten

1. **Haus Visualisierung ab 1.12.0** installieren, im Panel Einstellungen → **Displays** → „Display hinzufügen“,
   Name vergeben (die Kennung, z. B. `flur`, steht darunter), Seiten und Kacheln wählen, speichern.
2. Dieses Repository in den ESPHome-Konfigurationsordner kopieren (das Repository ist privat, `github://`-Pakete
   gehen deshalb nur mit Token): die Ordner `geraete/` und `haus-display/` und eine Gerätedatei nach dem Beispiel
   `haus-display-flur.yaml`.
3. In der Gerätedatei `display_id` auf die Kennung aus Schritt 1 setzen, `secrets.yaml` ergänzen
   (`haus_display_api_key`, `haus_display_ota`, `wifi_ssid`, `wifi_password`), flashen (ESPHome ab 2025.7, getestet
   mit 2026.11).
4. Gerät in Home Assistant hinzufügen und in den Geräteoptionen von ESPHome **„Darf Home-Assistant-Aktionen
   ausführen“** einschalten – sonst kommen Tipps (Gute Nacht, Hausmodus) nicht an.

Mehrere Displays: je Display eine eigene Gerätedatei mit eigener `display_id` und eigenem Namen.

## Bedienung

- **Start**: Uhr und Datum, Wetter (heute und morgen), Hausmodus (Tipp → Seite Haus), bis zu vier Kacheln, darunter die
  Hinweiszeile (Alarm, abends „Gute Nacht – 3 Punkte offen“ mit „Prüfen“, Meldung oder fertiges Gerät).
- **Gute Nacht**: offene Punkte mit Knopf je Punkt, „Alles schließen“, „Nacht einschalten“ bzw. „Trotzdem Nacht“.
- **Energie**: Fluss PV, Netz, Akku, Haus; Autarkie und Eigenverbrauch heute, Preis jetzt.
- **Klima**: bis zu acht Räume mit Temperatur und Feuchte (gelb bei Schimmelrisiko).
- **Haus**: Hausmodus umschalten (vor Nacht/Abwesend erst der Gute-Nacht-Check), Meldungen, fertige Geräte.
- **Helligkeit**: Tag/Nacht aus den Einstellungen (Nacht im Hausmodus „Nacht“, 0 = aus). Berühren macht 30 s hell,
  eine neue Alarm-Meldung ebenfalls (abschaltbar).

## Aufbau

| Datei | Inhalt |
|---|---|
| `haus-display-flur.yaml` | Beispiel für ein Gerät (Name, Kennung, WLAN, API) |
| `geraete/guition-4848s040.yaml` | Pins, Bildschirm, Touch, Hintergrundlicht |
| `haus-display/basis.yaml` | Oberfläche (LVGL), Abo der Entität, Dienstaufruf, Helligkeit |
| `haus-display/haus_display.h` | Zeichnen: JSON aus den Attributen auf die Widgets, Icon-Tabelle, Protokollversion |
| `haus-display/materialdesignicons-webfont.ttf` | Material Design Icons 7.4.47 (Lizenz: `materialdesignicons-LICENSE.txt`) |

Neue Icons: Name und Codepoint in `ICONS` in `haus_display.h` und unter `glyphs` beider MDI-Schriften in
`basis.yaml` eintragen (Codepoints aus `@mdi/font`, CSS-Datei).

## Prüfen

`esphome config haus-display-flur.yaml` mit einer `secrets.yaml` mit Platzhaltern prüft die Konfiguration;
`esphome compile …` baut die Firmware ohne Gerät.
