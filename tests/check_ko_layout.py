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

base, ko, lower, raise_layer, adjust = [layer(name) for name in ("_BASE", "_HANGUL", "_LOWER", "_RAISE", "_ADJUST")]
for pos, code in [(4, "KC_CIRC"), (14, "KO_LANG"), (18, "KC_SPC"), (24, "KC_AT"), (25, "_______"), (26, "_______")]:
    assert ko[pos] == base[pos] == code, (pos, code)
assert [base[i] for i in (37, 38)] == ["KC_NO", "KC_NO"]
assert raise_layer[38] == "_______" and raise_layer[14] == "KC_HASH"
assert [lower[i] for i in (4, 14, 24)] == ["DM_PLY2", "KO_SYNC", "DM_PLY1"]
assert [adjust[i] for i in (4, 14, 24)] == ["DM_REC2", "DM_RSTP", "DM_REC1"]
assert lower[39] == "TMUX_ADJ"
assert sum(keys.count("KO_SYNC") for keys in (base, ko, lower, raise_layer, adjust)) == 1
assert "KO_PRACTICE" not in keymap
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
