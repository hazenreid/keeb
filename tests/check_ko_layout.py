#!/usr/bin/env python3
"""Check the native two-set layout against English and taja physical positions."""
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
keymap = (root / "keymap/keymap.c").read_text()

def layer(name):
    keys = [s.strip() for s in re.search(r"\[" + name + r"\]\s*=\s*LAYOUT\((.*?)\)", keymap, re.S)[1].split(",")]
    assert len(keys) == 44, name
    return keys

base, ko, raise_layer = [layer(name) for name in ("_BASE", "_HANGUL", "_RAISE")]
for pos, code in [(4, "KC_CIRC"), (14, "KO_LANG"), (18, "KC_SPC"), (24, "KC_AT"), (25, "_______"), (26, "_______")]:
    assert ko[pos] == base[pos] == code, (pos, code)
assert base[38] == "KO_SYNC" and raise_layer[38] == "KO_PRACTICE"
assert ko[32:] == ["_______"] * 12
grid, originals = ko[:25] + ko[27:32], base[:25] + base[27:32]
letters = [k for k in grid if re.fullmatch(r"KC_[A-Z]", k)]
assert sorted(letters) == ["KC_" + c for c in "ABCDEFGHIJKLMNOPQRSTUVWXYZ"]
layout = "".join(k[-1].lower() if k in letters else "." for k in grid)
assert layout == "mujs.cazthgkel.fdr.wnpyo.vqxbi"
shortcuts = [s.strip() for s in re.search(r"ko_shortcuts\[\] PROGMEM = \{(.*?)\};", keymap, re.S)[1].split(",")]
assert shortcuts == [originals[grid.index("KC_" + c)] for c in "ABCDEFGHIJKLMNOPQRSTUVWXYZ"]
if len(sys.argv) > 1:
    assert layout == "".join(Path(sys.argv[1]).read_text().splitlines())
print("PASS: all 26 native keys, fixed symbols/Space/LANG, unused center, SYNC and English shortcuts; taja mapping" if len(sys.argv) > 1 else "PASS: all 26 native keys, fixed symbols/Space/LANG, unused center, SYNC and English shortcuts")
