"""Dateien für ein Firmware-Release beschreiben: python3 tools/manifest.py <version> <ordner>.

Schreibt in <ordner>
- manifest.json für ESP Web Tools (Flashen aus dem Browser),
- firmware.json für die Haus Visualisierung: Version, Protokoll (hd::PROTOKOLL aus haus_display.h), Commit und je
  Datei Größe und SHA-256 (bei der OTA-Datei auch MD5, die das Gerät beim Update prüft). Die Integration lädt nur
  Releases, deren Protokoll zu ihr passt, und prüft jede Datei gegen diese Angaben.
Die beiden .bin-Dateien müssen schon im Ordner liegen.
"""
import hashlib
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
version, out = sys.argv[1], Path(sys.argv[2])
manifest = {
    "name": "Haus Display",
    "version": version,
    "home_assistant_domain": "esphome",
    "new_install_prompt_erase": True,
    "builds": [{"chipFamily": "ESP32-S3", "ota": {"path": "haus-display.ota.bin"},
                "parts": [{"path": "haus-display.factory.bin", "offset": 0}]}],
}
(out / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")

m = re.search(r"static const int PROTOKOLL = (\d+);", (ROOT / "haus-display/haus_display.h").read_text(encoding="utf-8"))
if not m:
    raise SystemExit("hd::PROTOKOLL nicht in haus_display.h gefunden")
dateien = {}
for name in ("manifest.json", "haus-display.factory.bin", "haus-display.ota.bin"):
    body = (out / name).read_bytes()
    dateien[name] = {"groesse": len(body), "sha256": hashlib.sha256(body).hexdigest()}
    if name.endswith(".ota.bin"):
        dateien[name]["md5"] = hashlib.md5(body).hexdigest()
meta = {"version": version, "protokoll": int(m.group(1)), "commit": os.environ.get("COMMIT", ""), "dateien": dateien}
(out / "firmware.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
print(f"Firmware {version}, Protokoll {meta['protokoll']}")
