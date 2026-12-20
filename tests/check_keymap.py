#!/usr/bin/env python3
"""Check the shared English/Hangul physical layer and macro positions."""
import re
from pathlib import Path

root = Path(__file__).resolve().parents[1]
keymap = (root / "keymap/keymap.c").read_text()

def layer(name):
    keys = [s.strip() for s in re.search(r"\[" + name + r"\]\s*=\s*LAYOUT\((.*?)\)", keymap, re.S)[1].split(",")]
    assert len(keys) == 44, name
    return keys

assert set(re.findall(r"\[(_[A-Z]+)\]\s*=\s*LAYOUT", keymap)) == {"_BASE", "_LOWER", "_RAISE", "_ADJUST"}
assert re.search(r"^#define\s+LANG\s+C\(KC_SPC\)", keymap, re.M)
base, lower, raise_layer, adjust = [layer(n) for n in ("_BASE", "_LOWER", "_RAISE", "_ADJUST")]
grid = base[:25] + base[27:32]
assert sorted(k for k in grid if re.fullmatch(r"KC_[A-Z]", k)) == ["KC_" + c for c in "ABCDEFGHIJKLMNOPQRSTUVWXYZ"]
assert "".join(k[-1].lower() if re.fullmatch(r"KC_[A-Z]", k) else "." for k in grid) == "buof.zmlgvrien.jat.dwxys.qhkcp"
assert [base[i] for i in (4, 14, 18, 24)] == ["KC_CIRC", "KC_0", "KC_SPC", "KC_AT"]
assert [lower[i] for i in (4, 14, 24)] == ["DM_PLY2", "KC_NO", "DM_PLY1"]
assert [adjust[i] for i in (4, 14, 24)] == ["DM_REC2", "DM_RSTP", "DM_REC1"]
assert raise_layer[14] == "KC_HASH"
assert lower[39] == "TMUX_ADJ"
assert raise_layer[36] == "LANG_ADJ"
assert re.search(r"^#define\s+LANG_ADJ\s+LT\(_ADJUST, KC_SPC\)", keymap, re.M)
assert "tap_code16(keycode == TMUX_ADJ ? TMUX : LANG);" in keymap
print("PASS: shared letter layer, Ctrl+Space, and macro positions")
