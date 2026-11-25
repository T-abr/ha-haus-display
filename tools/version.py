#!/usr/bin/env python3
"""Firmware-Version erhöhen (so ruft es der Workflow „Firmware bauen“ beim Start per Knopf auf).

  python3 tools/version.py patch|minor|major|X.Y.Z

Quelle ist `version:` in haus-display.yaml; die Überschrift der README zieht mit. Gibt die neue Version aus.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
YAML = ROOT / "haus-display.yaml"
README = ROOT / "README.md"
YAML_RE = re.compile(r'^(\s+version: ")([^"]+)(")', re.M)
README_RE = re.compile(r"^# Haus Display \S+$", re.M)


def naechste(cur: str, teil: str) -> str:
    if re.fullmatch(r"\d+\.\d+\.\d+", teil):
        return teil
    major, minor, patch = (int(x) for x in cur.split("."))
    if teil == "major":
        return f"{major + 1}.0.0"
    if teil == "minor":
        return f"{major}.{minor + 1}.0"
    if teil == "patch":
        return f"{major}.{minor}.{patch + 1}"
    raise SystemExit(f"Unbekannt: {teil}")


def main() -> int:
    text = YAML.read_text(encoding="utf-8")
    m = YAML_RE.search(text)
    if not m:
        print("version: nicht in haus-display.yaml gefunden.", file=sys.stderr)
        return 1
    neu = naechste(m.group(2), sys.argv[1])
    YAML.write_text(YAML_RE.sub(rf"\g<1>{neu}\g<3>", text, count=1), encoding="utf-8")
    README.write_text(README_RE.sub(f"# Haus Display {neu}", README.read_text(encoding="utf-8"), count=1), encoding="utf-8")
    print(neu)
    return 0


if __name__ == "__main__":
    sys.exit(main())
