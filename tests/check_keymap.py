#!/usr/bin/env python3
"""Check all physical keys in the optimized QMK layers and preserved shortcuts."""
import re
from pathlib import Path

root = Path(__file__).resolve().parents[1]
keymap = (root / "keymap/keymap.c").read_text()
rules = (root / "keymap/rules.mk").read_text()

def layer(name):
    keys = [s.strip() for s in re.search(r"\[" + name + r"\]\s*=\s*LAYOUT\((.*?)\)", keymap, re.S)[1].split(",")]
    assert len(keys) == 44, name
    return keys

expected = {
    "_BASE": (
        "KC_B KC_U KC_O KC_F KC_TILD KC_Z KC_M KC_L KC_P KC_X "
        "KC_R KC_I KC_E KC_N KC_GRV KC_J KC_A KC_T KC_SPC KC_D "
        "KC_W KC_K KC_Y KC_S KC_NO _______ _______ KC_Q KC_H KC_V KC_C KC_G "
        "OS_LGUI OS_LALT OS_LCTL OS_LSFT LOWER KC_NO KC_NO RAISE OS_LSFT OS_RCTL OS_RALT OS_RGUI"
    ),
    "_LOWER": (
        "KC_HOME KC_PGDN KC_PGUP KC_END KC_NO KC_SLSH KC_7 KC_8 KC_9 KC_MINS "
        "KC_LEFT KC_DOWN KC_UP KC_RGHT KC_NO KC_ASTR KC_4 KC_5 KC_6 KC_PLUS "
        "KC_TAB KC_BSPC KC_ESC KC_ENT KC_NO _______ _______ KC_DOT KC_1 KC_2 KC_3 KC_0 "
        "_______ _______ _______ _______ _______ _______ _______ TMUX_ADJ _______ _______ _______ _______"
    ),
    "_RAISE": (
        "KC_LBRC KC_MINS KC_LCBR KC_RCBR KC_PLUS KC_BSLS KC_LT KC_GT KC_SLSH KC_RBRC "
        "KC_EXLM KC_DQT KC_LPRN KC_RPRN KC_PERC KC_DLR KC_EQL KC_DOT KC_UNDS KC_COMM "
        "KC_QUES KC_QUOT KC_PIPE KC_AMPR KC_AT _______ _______ KC_CIRC KC_COLN KC_SCLN KC_HASH KC_ASTR "
        "_______ _______ _______ _______ LANG_ADJ _______ _______ _______ _______ _______ _______ _______"
    ),
    "_ADJUST": (
        "KC_MUTE KC_BRID KC_BRIU KC_MPLY KC_NO KC_INS KC_F7 KC_F8 KC_F9 KC_F12 "
        "KC_MRWD KC_VOLD KC_VOLU KC_MFFD KC_NO KC_CAPS KC_F4 KC_F5 KC_F6 KC_F11 "
        "KC_NO KC_NO KC_NO KC_NO KC_NO _______ _______ KC_DEL KC_F1 KC_F2 KC_F3 KC_F10 "
        "_______ _______ _______ _______ _______ _______ _______ _______ _______ _______ _______ _______"
    ),
}
assert set(re.findall(r"\[(_[A-Z]+)\]\s*=\s*LAYOUT", keymap)) == set(expected)
for name, keys in expected.items():
    assert layer(name) == keys.split(), name

base, lower, raise_layer, adjust = [layer(n) for n in ("_BASE", "_LOWER", "_RAISE", "_ADJUST")]
assert sorted(k for k in base + raise_layer if re.fullmatch(r"KC_[A-Z]", k)) == ["KC_" + c for c in "ABCDEFGHIJKLMNOPQRSTUVWXYZ"]
assert sum(bool(re.fullmatch(r"KC_[A-Z]", k)) for k in base) == 26
assert sorted(k for k in lower if re.fullmatch(r"KC_[0-9]", k)) == ["KC_" + str(n) for n in range(10)]
symbols = """KC_EXLM KC_DQT KC_HASH KC_DLR KC_PERC KC_AMPR KC_QUOT KC_LPRN KC_RPRN KC_ASTR KC_PLUS KC_COMM KC_MINS KC_DOT KC_SLSH KC_COLN KC_SCLN KC_LT KC_EQL KC_GT KC_QUES KC_AT KC_LBRC KC_BSLS KC_RBRC KC_CIRC KC_UNDS KC_GRV KC_LCBR KC_PIPE KC_RCBR KC_TILD""".split()
assert all((base + raise_layer).count(k) == 1 for k in symbols)
assert sorted(k for k in lower if k in symbols) == sorted("KC_SLSH KC_ASTR KC_MINS KC_PLUS KC_DOT".split())
assert "_MEDIA" not in keymap and "MEDIA_TOGGLE" not in keymap
assert "DM_" not in keymap
assert re.search(r"^DYNAMIC_MACRO_ENABLE\s*=\s*no$", rules, re.M)
assert re.search(r"^#define\s+LANG\s+C\(KC_SPC\)", keymap, re.M)
assert re.search(r"^#define\s+TMUX\s+C\(KC_B\)", keymap, re.M)
assert re.search(r"^#define\s+LANG_ADJ\s+LT\(_ADJUST, KC_SPC\)", keymap, re.M)
assert re.search(r"^#define\s+TMUX_ADJ\s+LT\(_ADJUST, KC_B\)", keymap, re.M)
assert "tap_code16(keycode == TMUX_ADJ ? TMUX : LANG);" in keymap
assert "ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL)" in keymap
print("PASS: all four layers, 26 letters, 32 symbols, 10 digits, shortcuts, and no dynamic macros")
