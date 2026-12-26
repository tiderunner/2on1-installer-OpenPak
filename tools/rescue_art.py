"""Draw the screens of the rescue payload: python3 tools/rescue_art.py
Writes rescue/art.h (palette + run length encoded pixels), docs/rescue.png (preview) and
romfs/openpak_home_nobox.bmp (the icon of the hekate boot entry)."""
import colorsys
from PIL import Image, ImageDraw, ImageFont

BG, PLATE, DIALOG, LINE = (28, 28, 28), (46, 46, 46), (52, 52, 54), (78, 78, 82)
DARK = (24, 24, 28)
FG, SUB, ACCENT, TEAL = (242, 242, 242), (164, 164, 170), (32, 204, 255), (78, 211, 196)
W, H = 1280, 720
CARDS = [(130, 230), (500, 230), (870, 230)]          # x, y of the three 280 x 280 cards
CARD = 280


def font(size, bold=False):
    return ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans%s.ttf' % ('-Bold' if bold else ''), size)


def center(d, cx, y, text, f, fill):
    d.text((cx - d.textlength(text, font=f) / 2, y), text, font=f, fill=fill)


def logo(d, x, y, u, fill=TEAL, hole=BG):
    d.rounded_rectangle([x, y, x + 34 * u, y + 34 * u], 9 * u, fill=fill)
    for i in range(3):
        px = x + (5 + 9 * i) * u
        d.rounded_rectangle([px, y + 10 * u, px + 7 * u, y + 17 * u], 2 * u, fill=hole)
    d.rounded_rectangle([x + 5 * u, y + 22 * u, x + 30 * u, y + 26 * u], 2 * u, fill=hole)


def main_screen():
    im = Image.new('RGB', (W, H), BG)
    d = ImageDraw.Draw(im)
    logo(d, 56, 30, 1.2)
    d.text((116, 34), 'OpenPak HOME', font=font(30, True), fill=FG)
    d.text((388, 40), 'Rettung / Rescue', font=font(24), fill=SUB)
    d.line([30, 88, W - 30, 88], fill=LINE, width=1)
    center(d, W / 2, 130, 'HOME startet nicht mehr? / HOME does not start?', font(28), FG)
    items = [('Design abschalten', 'Disable design'), ('Zurück zu hekate', 'Back to hekate'),
             ('Ausschalten', 'Power off')]
    for i, ((x, y), (de, en)) in enumerate(zip(CARDS, items)):
        d.rounded_rectangle([x, y, x + CARD, y + CARD], 18, fill=PLATE)
        cx, cy = x + CARD / 2, y + 100
        if i == 0:                                    # the logo, struck through
            logo(d, cx - 51, cy - 51, 3, TEAL, PLATE)
            d.line([cx - 60, cy + 60, cx + 60, cy - 60], fill=PLATE, width=22)
            d.line([cx - 60, cy + 60, cx + 60, cy - 60], fill=FG, width=9)
        elif i == 1:                                  # arrow back
            d.line([cx - 40, cy, cx + 55, cy], fill=ACCENT, width=16)
            d.polygon([(cx - 62, cy), (cx - 20, cy - 40), (cx - 20, cy + 40)], fill=ACCENT)
        else:                                         # power symbol
            d.arc([cx - 50, cy - 46, cx + 50, cy + 54], -55, 235, fill=SUB, width=12)
            d.line([cx, cy - 62, cx, cy], fill=SUB, width=12)
        center(d, cx, y + 190, de, font(26, True), FG)
        center(d, cx, y + 228, en, font(20), SUB)
    d.line([30, 646, W - 30, 646], fill=LINE, width=1)
    foot = 'Antippen / Tap      oder / or      Lautstärke + Power'
    d.text((W - 56 - d.textlength(foot, font=font(22)), 668), foot, font=font(22), fill=FG)
    d.text((56, 668), 'Testversion 4', font=font(22), fill=SUB)
    return im


def dialog(title, de, en):
    im = Image.new('RGB', (760, 280), DIALOG)
    d = ImageDraw.Draw(im)
    d.rectangle([0, 0, 759, 279], outline=LINE, width=2)
    center(d, 380, 40, title, font(32, True), FG)
    center(d, 380, 112, de, font(24), FG)
    center(d, 380, 150, en, font(20), SUB)
    center(d, 380, 222, 'Antippen oder Power / Tap or power', font(24, True), ACCENT)
    return im


def encode(name, im):
    q = im.quantize(32, dither=Image.Dither.NONE)
    pal = q.getpalette()[:32 * 3]
    px = q.tobytes()
    out, i = [], 0
    while i < len(px):
        n = 1
        while n < 262 and i + n < len(px) and px[i + n] == px[i]:
            n += 1
        # one byte: colour in the low five bits, length 1-7 above; 0 = the next byte holds length - 7
        out += [px[i] | n << 5] if n < 8 else [px[i], n - 7]
        i += n
    colors = ', '.join('0xFF%02X%02X%02X' % tuple(pal[j:j + 3]) for j in range(0, len(pal), 3))
    return ('#define %s_W %d\n#define %s_H %d\n' % (name.upper(), im.width, name.upper(), im.height)
            + 'static const u32 %s_pal[] = {%s};\n' % (name, colors)
            + 'static const u8 %s_rle[] = {%s};\n' % (name, ','.join(map(str, out)))), len(out)


screens = {
    'main_screen': main_screen(),
    'dlg_test': dialog('Testversion', 'Es wurde nichts verändert.', 'Test version: nothing was changed.'),
    'dlg_nohekate': dialog('hekate nicht gefunden', 'reboot_payload.bin und update.bin fehlen. Bitte ausschalten.',
                           'Both files are missing. Please power off.'),
}
parts, total = [], 0
for name, im in screens.items():
    text, size = encode(name, im)
    parts.append(text)
    total += size
open('rescue/art.h', 'w').write('// Made by tools/rescue_art.py. Do not edit.\n' + ''.join(parts))

preview = screens['main_screen'].copy()               # with the ring the payload draws
d = ImageDraw.Draw(preview)
x, y = CARDS[0]
for t in range(6):
    o = 5 + t
    x0, y0, x1, y1 = x - o, y - o, x + CARD - 1 + o, y + CARD - 1 + o
    for k in range(x0, x1 + 1):
        for yy in (y0, y1):
            d.point((k, yy), tuple(int(c * 255) for c in colorsys.hsv_to_rgb(((k - x0 + yy - y0) % 560) / 560, .7, 1)))
    for k in range(y0, y1 + 1):
        for xx in (x0, x1):
            d.point((xx, k), tuple(int(c * 255) for c in colorsys.hsv_to_rgb(((xx - x0 + k - y0) % 560) / 560, .7, 1)))
preview.save('docs/rescue.png')

# hekate wants a 192 x 192, 32 bit BMP; "_nobox" leaves out its own frame.
icon = Image.new('RGBA', (768, 768))
logo(ImageDraw.Draw(icon), 80, 80, 608 / 34, TEAL + (255,), DARK + (255,))
icon.resize((192, 192), Image.LANCZOS).save('romfs/openpak_home_nobox.bmp')
print('image bytes:', total)
