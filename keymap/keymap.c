#include QMK_KEYBOARD_H

enum my_layers {
	_BASE,
	_HANGUL,
	_LOWER,
	_RAISE,
	_ADJUST,
};

#define LOWER    OSL(_LOWER)
#define RAISE    OSL(_RAISE)
#define ADJUST   MO(_ADJUST)
#define TMUX_ADJ LT(_ADJUST, KC_B) // tap: Ctrl+B (tmux prefix), hold: ADJUST
#ifndef KO_LANG_KEY
#ifdef CHAM_LANG_KEY
#define KO_LANG_KEY CHAM_LANG_KEY // compatibility with previous configuration
#else
#define KO_LANG_KEY C(KC_SPC) // macOS: select previous input source
#endif
#endif
#define TMUX     C(KC_B)


enum ko_keycodes { KO_LANG = SAFE_RANGE, KO_SYNC, KO_PRACTICE };

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
	[_BASE] = LAYOUT(
			KC_B,    KC_U,    KC_O,    KC_F,    KC_CIRC,                   KC_Z,    KC_M,    KC_L,    KC_G,    KC_V,
			KC_R,    KC_I,    KC_E,    KC_N,    KO_LANG,                      KC_J,    KC_A,    KC_T,    KC_SPC,  KC_D,
			KC_W,    KC_X,    KC_Y,    KC_S,    KC_AT,   _______, _______, KC_Q,    KC_H,    KC_K,    KC_C,    KC_P,
			OS_LGUI, OS_LALT, OS_LCTL, OS_LSFT, LOWER,   KC_NO,   KO_SYNC, RAISE,   OS_LSFT, OS_RCTL, OS_RALT, OS_RGUI
			),

    // Optimized native two-set: send standard HID letters to the OS IME.
    // Space, ^, @, LANG and the two unused center keys match the base.
    [_HANGUL] = LAYOUT(
            KC_M    , KC_U    , KC_J    , KC_S    , KC_CIRC ,                   KC_C    , KC_A    , KC_Z    , KC_T    , KC_H    ,
            KC_G    , KC_K    , KC_E    , KC_L    , KO_LANG ,                   KC_F    , KC_D    , KC_R    , KC_SPC  , KC_W    ,
            KC_N    , KC_P    , KC_Y    , KC_O    , KC_AT   , _______, _______, KC_V    , KC_Q    , KC_X    , KC_B    , KC_I    ,
            _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
            ),

	[_LOWER] = LAYOUT(
			KC_HOME, KC_PGDN, KC_PGUP, KC_END,  _______,                   KC_SLSH, KC_7,    KC_8,    KC_9,    KC_MINS,
			KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, DM_PLY2,                   KC_ASTR, KC_4,    KC_5,    KC_6,    KC_PLUS,
			KC_TAB,  KC_BSPC, KC_ESC,  KC_ENT,  DM_PLY1, _______, _______, KC_DOT,  KC_1,    KC_2,    KC_3,    KC_0,
			_______, _______, _______, _______, _______, _______, _______, TMUX_ADJ,_______, _______, _______, _______
			),

	[_RAISE] = LAYOUT(
			KC_BSLS, KC_LCBR, KC_RCBR, KC_SLSH, KC_GRV,                    KC_PERC, KC_PIPE, KC_AMPR, KC_ASTR, KC_QUES,
			KC_LT,   KC_LPRN, KC_RPRN, KC_SCLN, KC_HASH,                   KC_DLR,  KC_COLN, KC_COMM, KC_UNDS, KC_GT,
			KC_EXLM, KC_MINS, KC_EQL,  KC_DOT,  KC_PLUS, _______, _______, KC_TILD, KC_DQT,  KC_LBRC, KC_RBRC, KC_QUOT,
			_______, _______, _______, _______, ADJUST,  _______, KO_PRACTICE, _______, _______, _______, _______, _______
			),

	[_ADJUST] = LAYOUT(
			KC_MUTE, KC_BRID, KC_BRIU, KC_MPLY, DM_RSTP,                   KC_INS,  KC_F7,   KC_F8,   KC_F9,   KC_F12,
			KC_MRWD, KC_VOLD, KC_VOLU, KC_MFFD, DM_REC2,                   KC_CAPS, KC_F4,   KC_F5,   KC_F6,   KC_F11,
			_______, _______, _______, _______, DM_REC1, _______, _______, KC_DEL,  KC_F1,   KC_F2,   KC_F3,   KC_F10,
			_______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
			),
};

// In the Korean layer, Ctrl/Alt/GUI shortcuts retain their English physical
// positions. Ordinary unmodified and Shift-modified letters go through
// QMK normally, preserving HID holds, repeats, and the native OS IME.
static const uint16_t ko_shortcuts[] PROGMEM = {
    KC_M, KC_C, KC_Z, KC_A, KC_E, KC_J, KC_R, KC_V, KC_P, KC_O, KC_I, KC_N, KC_B,
    KC_W, KC_S, KC_X, KC_H, KC_T, KC_F, KC_G, KC_U, KC_Q, KC_D, KC_K, KC_Y, KC_L
};
_Static_assert(sizeof(ko_shortcuts) / sizeof(ko_shortcuts[0]) == 26, "shortcut table mismatch");

static uint32_t ko_held_shortcuts;
static bool ko_practice;

static uint8_t ko_mod_mask(void) {
    return get_mods() | get_weak_mods() | get_oneshot_mods();
}

// The OS input-source shortcut must not inherit a held/one-shot modifier.
// Do not consume the physical modifier itself; restore held modifiers after.
static void ko_switch_host(void) {
    const uint8_t mods = get_mods();
    const uint8_t weak = get_weak_mods();
    clear_mods();
    clear_weak_mods();
    clear_oneshot_mods();
    send_keyboard_report();
    tap_code16_delay(KO_LANG_KEY, 4);
    set_mods(mods);
    set_weak_mods(weak);
    send_keyboard_report();
    wait_ms(40);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    const bool pressed = record->event.pressed;
    if (keycode == KO_LANG || keycode == KO_SYNC || keycode == KO_PRACTICE) {
        if (pressed) {
            const bool korean_layer = layer_state_is(_HANGUL);
            bool switch_host = false;
            caps_word_off();

            if (keycode == KO_PRACTICE) {
                // RAISE -> SYNC: use the SAME letter layer with host English,
                // so taja receives the canonical two-set key stream.
                reset_oneshot_layer();
                if (ko_practice) {
                    layer_off(_HANGUL);
                    ko_practice = false;
                } else {
                    switch_host = korean_layer;
                    layer_on(_HANGUL);
                    ko_practice = true;
                }
            } else if (keycode == KO_LANG) {
                // From practice the host is already English. Enter Korean
                // without changing the physical Korean letter layer.
                if (ko_practice) {
                    ko_practice = false;
                    layer_on(_HANGUL);
                } else {
                    layer_invert(_HANGUL);
                }
                switch_host = true;
            } else {
                // SYNC never changes the host input source.
                if (ko_practice) {
                    ko_practice = false;
                    layer_off(_HANGUL);
                } else {
                    layer_invert(_HANGUL);
                }
            }

            if (switch_host) ko_switch_host();
        }
        return false;
    }

    if (keycode >= KC_A && keycode <= KC_Z) {
        const uint8_t i = keycode - KC_A;
        const uint32_t bit = (uint32_t)1 << i;
        const uint16_t shortcut = pgm_read_word(&ko_shortcuts[i]);
        if (!pressed && (ko_held_shortcuts & bit)) {
            ko_held_shortcuts &= ~bit;
            unregister_code16(shortcut);
            return false;
        }
        if (pressed && layer_state_is(_HANGUL)
            && (ko_mod_mask() & (MOD_MASK_CTRL | MOD_MASK_ALT | MOD_MASK_GUI))) {
            ko_held_shortcuts |= bit;
            register_code16(shortcut);
            return false;
        }
    }

    if (keycode == TMUX_ADJ && record->tap.count && pressed) {
        tap_code16(TMUX);
        return false;
    }
    return true;
}

const key_override_t del_key_override = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL);
const key_override_t *key_overrides[] = {
	&del_key_override,
};
