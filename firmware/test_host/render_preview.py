"""Turns the ASCII frame dumps written by the unit tests into a picture of the
LED board (red LEDs on black, 10 mm pitch). Usage:
    python3 render_preview.py preview.txt out.png [columns] [screen names...]"""
import sys
from PIL import Image, ImageDraw, ImageFont

src, dst = sys.argv[1], sys.argv[2]
cols = int(sys.argv[3]) if len(sys.argv) > 3 else 1
only = sys.argv[4:]
screens, name, rows = [], None, []
for line in open(src):
    line = line.rstrip("\n")
    if line.startswith("== "):
        if name: screens.append((name, rows))
        name, rows = line[3:], []
    elif line:
        rows.append(line)
if name: screens.append((name, rows))
if only:
    screens = [next(sc for sc in screens if sc[0] == n) for n in only]

P, R, M, LABEL = 12, 4, 16, 26          # pitch, LED radius, margin, label height
w = len(screens[0][1][0]) * P + 2 * M
h_one = 16 * P + 2 * M + LABEL
nrows = (len(screens) + cols - 1) // cols
img = Image.new("RGB", (w * cols + 10 * (cols - 1), h_one * nrows), (245, 245, 245))
d = ImageDraw.Draw(img)
try:
    font = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 16)
except OSError:
    font = ImageFont.load_default()
for i, (label, rows) in enumerate(screens):
    y0 = (i // cols) * h_one
    x0 = (i % cols) * (w + 10)
    d.text((x0 + M, y0 + 4), label, fill=(40, 40, 40), font=font)
    top = y0 + LABEL
    d.rectangle([x0, top, x0 + w, top + 16 * P + 2 * M], fill=(12, 12, 12))
    mid = x0 + M + 32 * P                  # seam between the two P10 panels
    d.line([mid - P // 2, top + 4, mid - P // 2, top + 16 * P + 2 * M - 4], fill=(40, 40, 40))
    for y, row in enumerate(rows):
        for x, c in enumerate(row):
            cx, cy = x0 + M + x * P + P // 2, top + M + y * P + P // 2
            col = (255, 40, 20) if c == "#" else (45, 12, 10)
            d.ellipse([cx - R, cy - R, cx + R, cy + R], fill=col)
img.save(dst)
print(dst, img.size)
