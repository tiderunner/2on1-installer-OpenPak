"""Draw this fork's icon.jpg and docs/cover.png: python3 tools/branding.py"""
from PIL import Image, ImageDraw, ImageFont

TEAL, DARK, FG, SUB = (78, 211, 196), (24, 24, 28), (246, 246, 248), (160, 160, 168)


def mark(size):
    s = size * 4
    im = Image.new('RGBA', (s, s))
    d = ImageDraw.Draw(im)
    u = s / 34
    d.rounded_rectangle([0, 0, s - 1, s - 1], 9 * u, fill=TEAL)
    for i in range(3):
        x = (5 + 9 * i) * u
        d.rounded_rectangle([x, 10 * u, x + 7 * u, 17 * u], 2 * u, fill=DARK)
    d.rounded_rectangle([5 * u, 22 * u, 30 * u, 26 * u], 2 * u, fill=DARK)
    return im.resize((size, size), Image.LANCZOS)


def font(size, bold=False):
    return ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans%s.ttf' % ('-Bold' if bold else ''), size)


icon = Image.new('RGB', (256, 256), DARK)
m = mark(172)
icon.paste(m, (42, 42), m)
icon.save('icon.jpg', quality=95)

cover = Image.new('RGB', (1280, 640), DARK)
m = mark(240)
cover.paste(m, (120, 200), m)
d = ImageDraw.Draw(cover)
d.text((430, 225), 'OpenPak HOME', font=font(92, True), fill=FG)
d.text((434, 345), 'Ein neues HOME-Menü für die Switch', font=font(34), fill=TEAL)
d.text((434, 398), 'basiert auf 2on1 Installer (MIT)', font=font(28), fill=SUB)
cover.save('docs/cover.png')
