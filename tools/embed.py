# Packs web/index.html, the languages (lang/*.json) and the app icon into a C header (beampad/index_html.h).
# PlatformIO runs it automatically before every build (extra_scripts); it can also be run by hand:
#   python3 tools/embed.py
import glob, json, os, re, struct, sys, zlib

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


def same_kind(en, x, key, warn):
    """Compares a translation with the English text; the web UI shows English for whatever does not fit."""
    if isinstance(en, str) or (isinstance(en, dict) and "one" in en and "other" in en):   # a text, or one that depends on a number
        forms = list(x.values()) if isinstance(x, dict) and isinstance(en, dict) and "other" in x else [x]
        allowed = set(re.findall(r"\{\d+\}", json.dumps(en)))
        for f in forms:
            if not isinstance(f, str) or not f.strip():
                warn(key, "missing or not a text")
            elif "<" in f:
                warn(key, 'must not contain "<"')
            elif set(re.findall(r"\{\d+\}", f)) - allowed:
                warn(key, "has a placeholder that the English text does not have")
            elif allowed - set(re.findall(r"\{\d+\}", f)) and "one" not in (x if isinstance(x, dict) else {}):
                warn(key, "leaves out " + ", ".join(sorted(allowed - set(re.findall(r"\{\d+\}", f)))))
        return
    items = list(enumerate(en)) if isinstance(en, list) else list(en.items())
    if type(x) is not type(en):
        return warn(key, "must be a list" if isinstance(en, list) else "must be a group of texts")
    for k, v in items:
        y = x[k] if (k in x if isinstance(x, dict) else k < len(x)) else None
        same_kind(v, y, "%s.%s" % (key, k) if key else str(k), warn)


def languages():
    """Reads lang/*.json. A faulty file stops the build; an untranslated text only gets a warning."""
    out = {}
    for path in sorted(glob.glob(os.path.join(ROOT, "lang", "*.json"))):
        name = os.path.basename(path)
        try:
            d = json.loads(open(path, encoding="utf-8-sig").read())
        except ValueError as e:
            sys.exit("lang/%s is not valid JSON: %s" % (name, e))
        if d.get("_code") != name[:-5] or not d.get("_language"):
            sys.exit('lang/%s: "_code" must be "%s", and "_language" the name of the language' % (name, name[:-5]))
        out[d["_code"]] = d
    en = out["en"]
    for code, d in out.items():
        same_kind(en, d, "", lambda key, why: print("lang/%s.json: %s: %s" % (code, key, why)))
        for key in d.keys() - en.keys():
            print("lang/%s.json: %s: unknown, not used" % (code, key))
            del d[key]
    return json.dumps(out, ensure_ascii=False, separators=(",", ":")).replace("<", "\\u003c")


html = open(os.path.join(ROOT, "web", "index.html"), encoding="utf-8").read()
MARK = "/*LANGS*/{}/*LANGS*/"
assert html.count(MARK) == 1
html = html.replace(MARK, languages())
assert ')HTML"' not in html
png = icon_png()
out = ["// AUTO-GENERATED FILE – edit web/index.html or lang/*.json instead, then run tools/embed.py", "#pragma once", "#include <Arduino.h>",
       'static const char INDEX_HTML[] PROGMEM = R"HTML(' + html + ')HTML";',
       "static const uint8_t ICON_PNG[] PROGMEM = {" + ",".join(str(b) for b in png) + "};",
       "static const size_t ICON_PNG_LEN = %d;" % len(png), ""]
path = os.path.join(ROOT, "beampad", "index_html.h")
new = "\n".join(out)
if not os.path.exists(path) or open(path, encoding="utf-8").read() != new:
    open(path, "w", encoding="utf-8").write(new)
    print("embed.py: beampad/index_html.h updated")
