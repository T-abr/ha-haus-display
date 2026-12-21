#!/usr/bin/env python3
"""Firmware-Version erhöhen (so rufen es die Workflows „Firmware bauen“ und „NSPanel bauen“ beim Start per Knopf auf).

  python3 tools/version.py [--nspanel] patch|minor|major|X.Y.Z

Quelle ist `version:` in haus-display.yaml, mit --nspanel in haus-nspanel.yaml (eigene Version, eigene Releases
nspanel-vX.Y.Z); beim Haus Display zieht die Überschrift der README mit. Gibt die neue Version aus.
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
    args = sys.argv[1:]
    nspanel = "--nspanel" in args
    args = [a for a in args if a != "--nspanel"]
    yaml = ROOT / "haus-nspanel.yaml" if nspanel else YAML
    text = yaml.read_text(encoding="utf-8")
    m = YAML_RE.search(text)
    if not m or len(args) != 1:
        print(f"version: nicht in {yaml.name} gefunden oder Aufruf falsch.", file=sys.stderr)
        return 1
    neu = naechste(m.group(2), args[0])
    yaml.write_text(YAML_RE.sub(rf"\g<1>{neu}\g<3>", text, count=1), encoding="utf-8")
    if nspanel:
        print(neu)
        return 0
    README.write_text(README_RE.sub(f"# Haus Display {neu}", README.read_text(encoding="utf-8"), count=1), encoding="utf-8")
    print(neu)
    return 0


if __name__ == "__main__":
    sys.exit(main())
