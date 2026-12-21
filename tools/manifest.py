"""Dateien für ein Firmware-Release beschreiben: python3 tools/manifest.py [--nspanel] <version> <ordner>.

Schreibt in <ordner>
- manifest.json für ESP Web Tools (Flashen aus dem Browser),
- firmware.json für die Haus Visualisierung: Version, Protokoll (hd::PROTOKOLL aus haus_display.h bzw. np::PROTOKOLL aus
  nspanel/nspanel.h), Commit und je Datei Größe und SHA-256 (bei der OTA-Datei auch MD5, die das Gerät beim Update
  prüft). Die Integration lädt nur Releases, deren Protokoll zu ihr passt, und prüft jede Datei gegen diese Angaben.
Die beiden .bin-Dateien (beim NSPanel auch alarm.tft) müssen schon im Ordner liegen.
"""
import hashlib
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
args = [a for a in sys.argv[1:] if a != "--nspanel"]
nspanel = "--nspanel" in sys.argv[1:]
version, out = args[0], Path(args[1])
if nspanel:
    name, stem, chip, header, muster, extra = ("Haus NSPanel", "haus-nspanel", "ESP32", "nspanel/nspanel.h",
                                               r"constexpr int PROTOKOLL = (\d+);", ("alarm.tft",))
else:
    name, stem, chip, header, muster, extra = ("Haus Display", "haus-display", "ESP32-S3", "haus-display/haus_display.h",
                                               r"static const int PROTOKOLL = (\d+);", ())
manifest = {
    "name": name,
    "version": version,
    "home_assistant_domain": "esphome",
    "new_install_prompt_erase": True,
    "builds": [{"chipFamily": chip, "ota": {"path": f"{stem}.ota.bin"},
                "parts": [{"path": f"{stem}.factory.bin", "offset": 0}]}],
}
(out / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")

m = re.search(muster, (ROOT / header).read_text(encoding="utf-8"))
if not m:
    raise SystemExit(f"PROTOKOLL nicht in {header} gefunden")
dateien = {}
for datei in ("manifest.json", f"{stem}.factory.bin", f"{stem}.ota.bin", *extra):
    body = (out / datei).read_bytes()
    dateien[datei] = {"groesse": len(body), "sha256": hashlib.sha256(body).hexdigest()}
    if datei.endswith(".ota.bin"):
        dateien[datei]["md5"] = hashlib.md5(body).hexdigest()
meta = {"version": version, "protokoll": int(m.group(1)), "commit": os.environ.get("COMMIT", ""), "dateien": dateien}
(out / "firmware.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
print(f"{name} {version}, Protokoll {meta['protokoll']}")
