"""Symbole der Firmware erzeugen: Name → Codepoint aus der mitgelieferten MDI-Schrift.

Schreibt die Tabelle ICONS in haus-display/haus_display.h und die Glyphenlisten der Schriften mdi_20/mdi_24 in
haus-display/schriften.yaml. Neue Symbole: Namen in tools/icons.txt eintragen, dann
    pip install fonttools && python3 tools/icons.py
Die Integration bietet für eigene Seiten nur diese Namen an (DISPLAY_ICONS in display.py, gleiche Liste).
"""
import pathlib
import re

from fontTools.ttLib import TTFont

ROOT = pathlib.Path(__file__).resolve().parent.parent
lines = [ln.split("#", 1)[0].strip() for ln in (ROOT / "tools/icons.txt").read_text().splitlines()]
names = sorted({ln for ln in lines if ln})
# Namen, die in der Schrift anders heißen (Alias aus @mdi/font)
ALIAS = {"circle-outline": "checkbox-blank-circle-outline"}
cmap = {v: k for k, v in TTFont(ROOT / "haus-display/materialdesignicons-webfont.ttf").getBestCmap().items()}
for a, g in ALIAS.items():
    if g in cmap:
        cmap[a] = cmap[g]
missing = [n for n in names if n not in cmap]
if missing:
    raise SystemExit(f"nicht in der Schrift: {', '.join(missing)}")

def utf8(cp: int) -> str:
    return "".join(f"\\x{b:02x}" for b in chr(cp).encode())

h = ROOT / "haus-display/haus_display.h"
table = ",\n".join(f'    {{"{n}", "{utf8(cmap[n])}"}}' for n in names)
src = re.sub(r"(static const IconDef ICONS\[\] = \{\n).*?(\n\};)", lambda m: m.group(1) + table + m.group(2), h.read_text(), flags=re.S)
h.write_text(src)

y = ROOT / "haus-display/schriften.yaml"
glyphs = "\n".join(f'      - "\\U{cmap[n]:08X}"  # {n}' for n in names)
src = re.sub(r"(    id: mdi_(?:20|24)\n    size: \d+\n    bpp: 4\n    glyphs:\n)(?:      - .*\n)+", lambda m: m.group(1) + glyphs + "\n", y.read_text())
y.write_text(src)
print(f"{len(names)} Symbole")
