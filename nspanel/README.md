# NSPanel EU als Alarm-Panel

Eigene Firmware (`haus-nspanel.yaml`) für das Sonoff NSPanel EU (3,5", Nextion NX4832F035_011, 480×320) als reines
Alarm-Panel, z. B. in der Garage. Die Oberfläche ist die fertige Nextion-Datei `alarm.tft` (sechs Seiten: unscharf,
scharf, offen, countdown, pin, alarm). Inhalte und Logik kommen von der Integration Haus Visualisierung
(`display_nspanel.py`, Schnittstelle im Abschnitt „NSPanel als Alarm-Panel“ von `DISPLAY_PROTOKOLL.md`); die Firmware
zeichnet nur, zählt den Countdown weiter und spielt die Töne.

## Was die Firmware kann

| Teil | Pin | In Home Assistant |
|---|---|---|
| Anzeige (Nextion, UART 115200) | TX 16, RX 17, Strom GPIO4 | Knopf „Anzeige laden“ (lädt `alarm.tft` per HTTP) |
| Summer | GPIO21 (RTTTL) | Töne: Klick, OK, Fehler, Ausgangsverzögerung (letzte 10 s schneller), Eingangsverzögerung, Alarm |
| Temperatur (NTC 10 kΩ, B 3950) | GPIO38 | Sensor „Temperatur“ + Zahl „Temperatur Korrektur“ (−10 … +10 °C) |
| Tasten links/rechts | GPIO14 / GPIO27 | Tipp `np:taste:l`/`r` an die Integration; welche Entität sie schalten, steht in den Einstellungen des Displays |
| Relais 1/2 (230 V, nicht potenzialfrei) | GPIO22 / GPIO19 | Schalter „Relais 1“ / „Relais 2“ (z. B. als Entität einer Taste) |

Ein Näherungssensor, Mikrofon, Lautsprecher oder Feuchtesensor ist nicht verbaut.

## Einrichten

1. Firmware bauen: die CI baut sie an jedem Pull Request (Artefakt `haus-nspanel-firmware`) mit; ein eigenes Release
   gibt es noch nicht.
2. Erstes Flashen per USB-Seriell-Adapter (3,3 V, GPIO0 beim Einschalten auf GND), z. B. mit
   [ESPHome Web](https://web.esphome.io) und `haus-nspanel.factory.bin`. Achtung: Platine vorher vom 230-V-Netz trennen.
3. WLAN über Improv oder den Hotspot `haus-nspanel-…`, dann in Home Assistant übernehmen (ESPHome, „Aktionen
   erlauben“ setzt die Visualisierung beim Übernehmen selbst).
4. Am Gerät „Anzeige laden“ drücken: die Firmware holt `alarm.tft` aus diesem Repository und spielt es auf den
   Nextion-Bildschirm (dauert einige Minuten). Eine andere Adresse geht über die Aktion `haus_anzeige_laden`.
5. In der Visualisierung unter Einstellungen → Geräte → Wanddisplays zuordnen; der Typ „NSPanel“ wird am Gerätenamen
   erkannt. Dort Garagentor, Torkontakt, Sirene, Tasten und Töne einstellen.

Updates über das Netz gehen danach mit `ota` per ESPHome; die Firmware des 4"-Displays bekommt ein NSPanel nie.
