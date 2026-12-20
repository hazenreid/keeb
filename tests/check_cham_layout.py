#!/usr/bin/env python3
"""Validate the physical mirror and optional taja source against the C test."""
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
keymap = (root / "keymap/keymap.c").read_text()
if "cham_shortcuts" not in keymap:
    print("SKIP: legacy Cham firmware check (use commit 1ef5356f); current main uses tests/check_ko_layout.py")
    sys.exit(0)
test = (root / "tests/cham_test.c").read_text()

def layer(name):
    block = re.search(r"\[" + name + r"\]\s*=\s*LAYOUT\((.*?)\)", keymap, re.S)[1]
    keys = [k.strip() for k in block.split(",")]
    assert len(keys) == 44
    return keys

def positions(keys):
    # Remove the two center symbol keys and the 12 modifier-row keys.
    assert keys[25:27] == ["KC_CIRC", "KC_AT"]
    return keys[:25] + keys[27:32]

def strings(source, name):
    return re.findall(r'"([^"]*)"', re.search(name + r"[^=]*=\s*[\[{](.*?)[\]}];", source, re.S)[1])

logical_ids = "qwertyuiopasdfghjk;zxcvbnm,./"
special = {"CH_SEMI": ";", "CH_COMMA": ",", "CH_DOT": ".", "CH_SLASH": "/", "KC_SPC": "_"}
physical = "qwertyuiopasdfghjkl;zxcvbnm,./"
normal = positions(layer("_HANGUL"))
mirror = "".join(special.get(k, k.removeprefix("CH_").lower()) for k in normal)
assert mirror == re.search(r'mirror_grid\[\] = "([^"]+)"', test)[1]
assert sorted(mirror.replace("_", "")) == sorted(logical_ids) and mirror[18] == "_"
# The raw practice layer must continue to send physical (not logical) IDs.
raw_special = {"KC_SCLN": ";", "KC_COMM": ",", "KC_DOT": ".", "KC_SLSH": "/", "KC_SPC": "l"}
raw = "".join(raw_special.get(k, k.removeprefix("KC_").lower()) for k in positions(layer("_PRACTICE")))
assert raw == physical
# Verify modifier shortcuts still output the English key at the same physical position.
base = layer("_BASE")
base = base[:25] + base[27:32]
shortcuts = re.search(r"cham_shortcuts\[\] PROGMEM = \{(.*?)\};", keymap, re.S)[1]
assert [k.strip() for k in shortcuts.split(",")] == [base[mirror.index(k)] for k in logical_ids]
mapping = {k: p for k, p in zip(mirror, physical)}
rust = Path(sys.argv[1]).read_text() if len(sys.argv) > 1 else None
for source, rust_name in [("initial", "CHO_KEYS"), ("vowel", "JUNG_KEYS"), ("final", "JONG_KEYS")]:
    canonical = strings(test, source + "_pos")
    transformed = ["".join(mapping[k] for k in path) for path in canonical]
    assert transformed == strings(test, source + "_mirror"), source
    if rust is not None:
        assert transformed == strings(rust, rust_name), rust_name
print("PASS: mirrored layer, raw practice, English shortcuts, canonical paths"
      + (", and taja physical positions" if rust is not None else ""))
