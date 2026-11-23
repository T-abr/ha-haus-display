# Hinweise für Claude-Sitzungen

Antworten auf Deutsch. Firmware (ESPHome) für Wanddisplays der Haus Visualisierung.
- Die Schnittstelle ist `DISPLAY_PROTOKOLL.md` im Repository ha-haus-visualisierung. Protokoll ändern = beide
  Repositories anpassen (`hd::PROTOKOLL` in `haus-display/haus_display.h`, `PROTOCOL` in `display.py`) und die
  Kompatibilitätstabellen in beiden READMEs nachziehen.
- Die Firmware rechnet nichts selbst; neue Inhalte gehören in die Integration.
- Prüfen: `esphome config haus-display.yaml`; bauen macht die CI (Actions „Firmware bauen“), im Cloud-Container ist
  dl.espressif.com gesperrt. Die CI legt die fertige Firmware auf den Zweig `firmware`; neue Firmware-Version =
  diese Dateien nach `custom_components/haus_visualisierung/firmware/` im Haupt-Repository kopieren.
