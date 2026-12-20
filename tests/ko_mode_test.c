// Test the real keymap's mode transitions and native passthrough with a
// minimal QMK API stand-in. Not an actual firmware build or USB/IME test.
#define QMK_KEYBOARD_H "qmk_mock.h"
#include "../keymap/keymap.c"
#include <stdio.h>

static bool key(uint16_t kc, bool pressed) {
    keyrecord_t event = {.event = {.pressed = pressed}};
    return process_record_user(kc, &event);
}
static void press(uint16_t kc) {
    assert(!key(kc, true));
    assert(!key(kc, false));
}
static void mode(bool korean_layer, bool practice, unsigned taps) {
    assert(layer_state_is(_HANGUL) == korean_layer);
    assert(ko_practice == practice);
    assert(mock_taps == taps);
}

int main(void) {
    mode(false, false, 0);
    // English -> Korean; plain/Shift letters go through QMK as-is.
    mock_mods = MOD_MASK_SHIFT;
    mock_weak = MOD_MASK_ALT;
    mock_oneshot = MOD_MASK_GUI;
    press(KO_LANG);
    mode(true, false, 1);
    assert(mock_tapped == KO_LANG_KEY);
    assert(mock_mods == MOD_MASK_SHIFT && mock_weak == MOD_MASK_ALT && mock_oneshot == 0);
    mock_weak = 0;
    assert(key(KC_A, true) && key(KC_A, false));
    mock_mods = 0;
    for (uint16_t k = KC_A; k <= KC_Z; ++k) {
        assert(key(k, true) && key(k, false));
    }
    // Physical English shortcut is preserved and released even if mods change.
    mock_mods = MOD_MASK_GUI;
    assert(!key(KC_A, true));
    assert(mock_registered == KC_M);
    mock_mods = 0;
    assert(!key(KC_A, false));
    assert(mock_unregistered == KC_M);
    // Korean -> practice changes only host to English; same native key layer.
    press(KO_PRACTICE); mode(true, true, 2);
    assert(key(KC_K, true) && key(KC_K, false));
    // Practice -> normal Korean toggles host without changing physical keys.
    press(KO_LANG); mode(true, false, 3);
    // Korean -> English changes both; SYNC never changes host.
    press(KO_LANG); mode(false, false, 4);
    press(KO_SYNC); mode(true, false, 4);
    press(KO_SYNC); mode(false, false, 4);
    // English -> practice without changing input source; both exit paths.
    press(KO_PRACTICE); mode(true, true, 4);
    press(KO_PRACTICE); mode(false, false, 4);
    press(KO_PRACTICE); mode(true, true, 4);
    press(KO_SYNC); mode(false, false, 4);
    assert(mock_resets == 4);
    puts("PASS: LANG/SYNC/practice, native letter and Shift passthrough, English shortcut press/release");
}
