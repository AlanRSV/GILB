#!/usr/bin/env python3
"""The UI's icons (firmware/drivers/fonts/icons_data.c) as the image's "icons" module.

Out of core A's code since 2026-12-01 (room for the Spine redesign): drivers/text_load.c loads the module
right after the fonts, into the fonts window, and points g_icons (drivers/icons.h) at it. Layout, as the C
struct icon_t with ICON_HAS_HALF 0: the magic "ICN1", the count (u32 LE), then each icon as its width (u8),
a pad byte and 12 rows (u16 LE, bit 15 the leftmost pixel): 26 bytes an icon.

    python3 tools/icons_bin.py firmware/drivers/fonts/icons_data.c build/cfw/icons.bin
"""
import re
import struct
import sys

src, out = sys.argv[1], sys.argv[2]
text = open(src, encoding='utf-8').read()
if re.search(r'#define\s+ICON_HAS_HALF\s+1', text):
    raise SystemExit('icons_bin.py: icons with half pixels (ICON_HAS_HALF 1) are not handled')
icons = re.findall(r'\{\s*(\d+)\s*,\s*\{([^}]*)\}\s*\}', text)
blob = bytearray(b'ICN1' + struct.pack('<I', len(icons)))
for w, rows in icons:
    vals = [int(v, 16) for v in re.findall(r'0x[0-9A-Fa-f]+', rows)]
    if len(vals) != 12:
        raise SystemExit(f'icons_bin.py: an icon with {len(vals)} rows')
    blob += struct.pack('<Bx12H', int(w), *vals)
open(out, 'wb').write(blob)
print(f'  icons module: {len(icons)} icons, {len(blob)} B -> {out}')
