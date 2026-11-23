"""Manifest für ESP Web Tools (Flashen aus dem Browser) schreiben: python3 tools/manifest.py <version> <ordner>."""
import json
import sys
from pathlib import Path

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
