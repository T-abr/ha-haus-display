"""Hintergrund des Displays wie in der Haus Visualisierung (stile.js, .bg) als 480 × 480-Bild in RGB565.

Der Verlauf wird in voller Farbtiefe gerechnet und dann mit einer 8×8-Bayer-Matrix auf die 32/64/32 Stufen von RGB565
gerastert. Die Pixel im PNG sind damit schon genau RGB565-Werte; ESPHome (image: type RGB565) übernimmt sie ohne neue
Stufen. Ohne Rasterung zeigt der dunkle Verlauf auf dem Display sichtbare Streifen.
    pip install pillow numpy && python3 tools/hintergrund.py
"""
import pathlib

import numpy as np
from PIL import Image

W = H = 480
# Radien in CSS-Pixeln wie im Panel: so sieht die Visualisierung auf einem 480 × 480 großen Bildschirm aus
VW, VH = W, H
y, x = np.mgrid[0:H, 0:W].astype(np.float64) + 0.5


def hexc(h: str) -> np.ndarray:
    return np.array([int(h[i:i + 2], 16) for i in (1, 3, 5)], dtype=np.float64)


# linear-gradient(160deg, #0c111d, #111a2c 50%, #0a0e17)
ang = np.deg2rad(160)
dx, dy = np.sin(ang), -np.cos(ang)
L = abs(W * dx) + abs(H * dy)
t = ((x - W / 2) * dx + (y - H / 2) * dy) / L + 0.5
c0, c1, c2 = hexc("#0c111d"), hexc("#111a2c"), hexc("#0a0e17")
t = t[..., None]
img = np.where(t < 0.5, c0 + (c1 - c0) * (t / 0.5), c1 + (c2 - c1) * ((t - 0.5) / 0.5))

# radial-gradient(<rx> <ry> at <cx> <cy>, <farbe> 0%, transparent <stop>) – von unten nach oben übereinander
for rx, ry, cx, cy, col, stop in [
    (800, 500, 0.60, 1.20, "#123a3a", 0.60),
    (900, 600, 1.08, 0.06, "#3a2a58", 0.55),
    (1100, 650, 0.12, -0.08, "#2a3e66", 0.62),
]:
    r = np.sqrt(((x - cx * W) / (rx * W / VW)) ** 2 + ((y - cy * H) / (ry * H / VH)) ** 2)
    a = np.clip(1 - r / stop, 0, 1)[..., None]
    img = img * (1 - a) + hexc(col) * a

# 8×8-Bayer auf RGB565
b = np.array([[0, 32, 8, 40, 2, 34, 10, 42], [48, 16, 56, 24, 50, 18, 58, 26], [12, 44, 4, 36, 14, 46, 6, 38],
              [60, 28, 52, 20, 62, 30, 54, 22], [3, 35, 11, 43, 1, 33, 9, 41], [51, 19, 59, 27, 49, 17, 57, 25],
              [15, 47, 7, 39, 13, 45, 5, 37], [63, 31, 55, 23, 61, 29, 53, 21]], dtype=np.float64)
thr = (np.tile(b, (H // 8, W // 8)) + 0.5) / 64
out = np.empty((H, W, 3), dtype=np.uint8)
for ch, bits in enumerate((5, 6, 5)):
    levels = (1 << bits) - 1
    q = np.floor(img[..., ch] / 255 * levels + thr)
    q = np.clip(q, 0, levels)
    out[..., ch] = np.round(q * 255 / levels).astype(np.uint8)
ziel = pathlib.Path(__file__).resolve().parent.parent / "haus-display/hintergrund.png"
Image.fromarray(out, "RGB").save(ziel, optimize=True)
print(ziel, ziel.stat().st_size, "Bytes")
