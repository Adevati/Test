"""Turns the ASCII frame dumps written by the unit tests into a picture of the
LED board (red LEDs on black, 10 mm pitch). Usage:
    python3 render_preview.py preview.txt out.png"""
import sys
from PIL import Image, ImageDraw, ImageFont

src, dst = sys.argv[1], sys.argv[2]
screens, name, rows = [], None, []
for line in open(src):
    line = line.rstrip("\n")
    if line.startswith("== "):
        if name: screens.append((name, rows))
        name, rows = line[3:], []
    elif line:
        rows.append(line)
if name: screens.append((name, rows))

P, R, M, LABEL = 12, 4, 16, 26          # pitch, LED radius, margin, label height
w = len(screens[0][1][0]) * P + 2 * M
h_one = 16 * P + 2 * M + LABEL
img = Image.new("RGB", (w, h_one * len(screens)), (245, 245, 245))
d = ImageDraw.Draw(img)
try:
    font = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 16)
except OSError:
    font = ImageFont.load_default()
for i, (label, rows) in enumerate(screens):
    y0 = i * h_one
    d.text((M, y0 + 4), label, fill=(40, 40, 40), font=font)
    top = y0 + LABEL
    d.rectangle([0, top, w, top + 16 * P + 2 * M], fill=(12, 12, 12))
    mid = M + 32 * P                       # seam between the two P10 panels
    d.line([mid - P // 2, top + 4, mid - P // 2, top + 16 * P + 2 * M - 4], fill=(40, 40, 40))
    for y, row in enumerate(rows):
        for x, c in enumerate(row):
            cx, cy = M + x * P + P // 2, top + M + y * P + P // 2
            col = (255, 40, 20) if c == "#" else (45, 12, 10)
            d.ellipse([cx - R, cy - R, cx + R, cy + R], fill=col)
img.save(dst)
print(dst, img.size)
