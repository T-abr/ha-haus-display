# Hinweise für Claude-Sitzungen

Antworten auf Deutsch. Firmware (ESPHome) für Wanddisplays der Haus Visualisierung.
- Die Schnittstelle ist `DISPLAY_PROTOKOLL.md` im Repository ha-haus-visualisierung. Protokoll ändern = beide
  Repositories anpassen (`hd::PROTOKOLL` in `haus-display/haus_display.h`, `PROTOCOL` in `display.py`) und die
  Kompatibilitätstabellen in beiden READMEs nachziehen.
- Die Firmware rechnet nichts selbst; neue Inhalte gehören in die Integration.
- Prüfen: `esphome config haus-display.yaml`; bauen macht die CI (Actions „Firmware bauen“, an Pull Requests nur bauen),
  im Cloud-Container ist dl.espressif.com gesperrt. Veröffentlicht wird nur per Knopf als GitHub-Release `vX.Y.Z`
  (mit `firmware.json`); die Integration lädt es selbst (`firmware.py`), nichts mehr ins Haupt-Repository kopieren.
- Welche Datei was enthält: Abschnitt „Aufbau“ in `README.md`. Die Oberfläche ist nach Themen in ESPHome-Pakete
  aufgeteilt (`haus-display/basis.yaml` bindet sie ein): nur die betroffene Datei lesen, z. B. `seiten/klima.yaml`.
  Neue Teile dort in `packages:` eintragen; die Reihenfolge bestimmt die Reihenfolge der Seiten und Widgets.
- Neue Icons: `tools/icons.txt` + `tools/icons.py` (schreibt `schriften.yaml` und `haus_display.h`), dieselbe Liste als `DISPLAY_ICONS` in `display.py` der Integration.
- Speicher und Rechenleistung des Displays sind knapp: neue Widgets/Schriften sparsam, Stile nur bei Änderung setzen.
  Labels bekommen Schrift und Grau über die Schriftstile in `oberflaeche/stile.yaml` (`styles: neben_15` statt
  `text_font`/`text_color`); keine neuen Schriftgrößen (Geist), vorhandene nutzen.
  Weiß kommt über die Flächenstile (`seite`, `karte`, `leer` …) und wird vererbt; Farbwerte so wählen, dass sie auch auf
  RGB565 gekürzt neutral bleiben.
- Die Firmware-Version zählt der Workflow „Firmware bauen“ beim Start per Knopf hoch (Eingabe patch/minor/major);
  Threads ändern `version:` nicht von Hand. Das NSPanel (`haus-nspanel.yaml`, `nspanel/`) hat eigene Version und eigenen
  Workflow „NSPanel bauen“ (Releases `nspanel-vX.Y.Z`); beide Firmwares unabhängig voneinander bauen.
- Entscheidungen bei Tobias erfragen. Firmware-Version und CI-Build nicht ungefragt: vorher fragen, ob jetzt oder
  später gebaut werden soll, damit sich Funktionen sammeln. Keine Screenshots, außer sie sind gewünscht.
