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
| Summer | GPIO21 (RTTTL) | Töne: Klick, OK, Fehler, Ausgangsverzögerung (letzte 10 s schneller), Eingangsverzögerung, Alarm; Lautstärke aus den Einstellungen des Displays |
| Temperatur (NTC 10 kΩ, B 3950) | GPIO38 | Sensor „Temperatur“ + Zahl „Temperatur Korrektur“ (−10 … +10 °C) |
| Tasten links/rechts | GPIO14 / GPIO27 | Tipp `np:taste:l`/`r` an die Integration; welche Entität sie schalten, steht in den Einstellungen des Displays |
| Relais 1/2 (230 V, nicht potenzialfrei) | GPIO22 / GPIO19 | Schalter „Relais 1“ / „Relais 2“ (z. B. als Entität einer Taste) |

Ein Näherungssensor, Mikrofon, Lautsprecher oder Feuchtesensor ist nicht verbaut.

## Einrichten

1. Firmware: Actions → „NSPanel bauen“ → „Run workflow“ veröffentlicht sie als eigenes Release `nspanel-vX.Y.Z`
   (getrennt von der Firmware des 4"-Displays, eigene Version in `haus-nspanel.yaml`). Die Haus Visualisierung lädt
   es selbst, sobald es ein NSPanel gibt (oder per „Nach Firmware suchen“ in Einstellungen → Displays).
2. Erstes Flashen per USB-Seriell-Adapter (3,3 V, GPIO0 beim Einschalten auf GND), am einfachsten direkt aus der
   Visualisierung: Einstellungen → Displays → „Neues Display einrichten“ → „NSPanel-Firmware … installieren“ (Chrome
   oder Edge über HTTPS). Alternativ `haus-nspanel.factory.bin` aus dem Release mit [ESPHome Web](https://web.esphome.io).
   Achtung: Platine vorher vom 230-V-Netz trennen.
3. Nach dem Flashen die Brücke GPIO0–GND lösen und das Panel einmal stromlos machen, erst dann startet die Firmware
   (mit Brücke bleibt es im Flash-Modus: kein Hotspot, kein WLAN). Die Anzeige bleibt bis Schritt 5 unverändert.
4. WLAN eintragen (nur 2,4 GHz), eingebaut ist keines. Entweder mit dem Handy: mit dem offenen Hotspot
   `haus-nspanel-xxxxxx` verbinden, Seite `http://192.168.4.1` öffnen, WLAN wählen. Oder am Adapter: im
   Installationsdialog der Visualisierung den Anschluss noch einmal wählen und das WLAN eintragen (Improv). Dann in der
   Visualisierung „Übernehmen“ (fügt es zu ESPHome hinzu und erlaubt ihm Aktionen).
5. Am Gerät „Anzeige laden“ drücken: die Firmware holt `alarm.tft` aus diesem Repository und spielt es auf den
   Nextion-Bildschirm (dauert einige Minuten). Eine andere Adresse geht über die Aktion `haus_anzeige_laden`.
   Bleibt die Anzeige bei 0 % stehen: Panel 30 Sekunden stromlos machen und nach zwei Minuten einmal neu drücken. Hilft
   das nicht, `alarm.tft` in den Ordner `www` von Home Assistant legen, Home Assistant neu starten (nur falls `www` neu
   ist) und die Aktion `esphome.haus_nspanel_…_haus_anzeige_laden` mit `http://<IP von Home Assistant>:8123/local/alarm.tft`
   ausführen (ohne HTTPS).
6. In der Visualisierung unter Einstellungen → Geräte → Wanddisplays zuordnen; der Typ „NSPanel“ wird am Gerätenamen
   erkannt. Dort Garagentor, Torkontakt, Sirene, Tasten, Töne, Lautstärke und Helligkeit einstellen.

Updates kommen danach über das Netz aus der Visualisierung: Update-Entität „Firmware Haus NSPanel“ bzw. „Update auf …“
im Reiter Displays (API-Aktion `haus_update`, Prüfung per MD5). Die Firmware des 4"-Displays bekommt ein NSPanel nie.
