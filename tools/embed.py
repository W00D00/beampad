# Packs web/index.html and the app icon into a C header (beampad/index_html.h).
# PlatformIO runs it automatically before every build (extra_scripts); it can also be run by hand:
#   python3 tools/embed.py
import os, struct, zlib

try:
    Import("env")  # noqa: F821  (under PlatformIO / SCons)
    ROOT = env.subst("$PROJECT_DIR")  # noqa: F821
except NameError:
    ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def icon_png(size=180):
    """Simple icon: dark background with a purple-pink glow, as PNG."""
    rows = []
    c = (size - 1) / 2
    for y in range(size):
        row = bytearray([0])
        for x in range(size):
            d = (((x - c) ** 2 + (y - c * 0.8) ** 2) ** 0.5) / size
            g = max(0.0, 1 - d * 2.6)
            r = int(17 + 220 * g)
            gg = int(19 + 70 * g * g)
            b = int(24 + 230 * g)
            row += bytes([min(r, 255), min(gg, 255), min(b, 255)])
        rows.append(bytes(row))
    raw = b"".join(rows)

    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)

    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 2, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


html = open(os.path.join(ROOT, "web", "index.html"), encoding="utf-8").read()
assert ')HTML"' not in html
png = icon_png()
out = ["// AUTO-GENERATED FILE – edit web/index.html instead, then run tools/embed.py", "#pragma once", "#include <Arduino.h>",
       'static const char INDEX_HTML[] PROGMEM = R"HTML(' + html + ')HTML";',
       "static const uint8_t ICON_PNG[] PROGMEM = {" + ",".join(str(b) for b in png) + "};",
       "static const size_t ICON_PNG_LEN = %d;" % len(png), ""]
path = os.path.join(ROOT, "beampad", "index_html.h")
new = "\n".join(out)
if not os.path.exists(path) or open(path, encoding="utf-8").read() != new:
    open(path, "w", encoding="utf-8").write(new)
    print("embed.py: beampad/index_html.h updated")
