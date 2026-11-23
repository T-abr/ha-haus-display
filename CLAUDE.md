# Hinweise für Claude-Sitzungen

Antworten auf Deutsch. Firmware (ESPHome) für Wanddisplays der Haus Visualisierung.
- Die Schnittstelle ist `DISPLAY_PROTOKOLL.md` im Repository ha-haus-visualisierung. Protokoll ändern = beide
  Repositories anpassen (`hd::PROTOKOLL` in `haus-display/haus_display.h`, `PROTOCOL` in `display.py`) und die
  Kompatibilitätstabellen in beiden READMEs nachziehen.
- Die Firmware rechnet nichts selbst; neue Inhalte gehören in die Integration.
- Prüfen: `esphome config haus-display-flur.yaml` (secrets.yaml mit Platzhaltern); bauen macht die CI
  (Actions „Firmware bauen“), im Cloud-Container ist dl.espressif.com gesperrt.
