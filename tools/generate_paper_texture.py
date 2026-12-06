import math
import random
from pathlib import Path

from PIL import Image, ImageDraw

random.seed(7)
size = 512
image = Image.new("RGB", (size, size), (244, 235, 213))
pixels = image.load()

for y in range(size):
    for x in range(size):
        noise = random.randint(-5, 5)
        pixels[x, y] = tuple(max(0, min(255, channel + noise)) for channel in pixels[x, y])

overlay = Image.new("RGBA", (size, size), (0, 0, 0, 0))
draw = ImageDraw.Draw(overlay)

for x in range(0, size, 7):
    draw.line((x, 0, x, size), fill=(172, 150, 110, 16), width=1)

draw.rectangle((18, 18, size - 19, size - 19), outline=(168, 126, 52, 150), width=3)
draw.rectangle((28, 28, size - 29, size - 29), outline=(168, 126, 52, 80), width=1)

for center_y in range(86, size, 104):
    for center_x in range(92, size, 104):
        for petal in range(5):
            angle = petal * 2.0 * math.pi / 5.0 - math.pi / 2.0
            px = center_x + 13.0 * math.cos(angle)
            py = center_y + 13.0 * math.sin(angle)
            draw.ellipse((px - 8, py - 8, px + 8, py + 8), fill=(178, 74, 60, 42))
        draw.ellipse((center_x - 6, center_y - 6, center_x + 6, center_y + 6), fill=(150, 116, 46, 70))

for _ in range(240):
    x = random.randint(34, size - 35)
    y = random.randint(34, size - 35)
    radius = random.choice((1, 1, 2))
    draw.ellipse((x - radius, y - radius, x + radius, y + radius), fill=(190, 152, 70, 90))

image = Image.alpha_composite(image.convert("RGBA"), overlay).convert("RGB")
output = Path(__file__).resolve().parents[1] / "resources" / "Textures" / "paper.png"
output.parent.mkdir(parents=True, exist_ok=True)
image.save(output)
print(output)
