#include QMK_KEYBOARD_H
#include "cham.h"

enum my_layers {
	_BASE,
	_HANGUL,
	_PRACTICE,
	_LOWER,
	_RAISE,
	_ADJUST,
};

#define LOWER    OSL(_LOWER)
#define RAISE    OSL(_RAISE)
#define ADJUST   MO(_ADJUST)
#define TMUX_ADJ LT(_ADJUST, KC_B) // tap: Ctrl+B (tmux prefix), hold: ADJUST
#ifndef CHAM_LANG_KEY
#define CHAM_LANG_KEY C(KC_SPC) // macOS: select previous input source
#endif
#ifndef CHAM_TAP_MS
#define CHAM_TAP_MS 4
#endif
#define TMUX     C(KC_B)


enum cham_keycodes {
    CH_Q = SAFE_RANGE, CH_W, CH_E, CH_R, CH_T, CH_Y, CH_U, CH_I, CH_O, CH_P,
    CH_A, CH_S, CH_D, CH_F, CH_G, CH_H, CH_J, CH_K, CH_SEMI,
    CH_Z, CH_X, CH_C, CH_V, CH_B, CH_N, CH_M, CH_COMMA, CH_DOT, CH_SLASH,
    CH_LANG, CH_SYNC, CH_PRACTICE,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
	[_BASE] = LAYOUT(
			KC_B,    KC_U,    KC_O,    KC_F,    KC_CIRC,                   KC_Z,    KC_M,    KC_L,    KC_G,    KC_V,
			KC_R,    KC_I,    KC_E,    KC_N,    KC_NO,                      KC_J,    KC_A,    KC_T,    KC_SPC,  KC_D,
			KC_W,    KC_X,    KC_Y,    KC_S,    KC_AT,   _______, _______, KC_Q,    KC_H,    KC_K,    KC_C,    KC_P,
			OS_LGUI, OS_LALT, OS_LCTL, OS_LSFT, LOWER,   CH_LANG, CH_SYNC, RAISE,   OS_LSFT, OS_RCTL, OS_RALT, OS_RGUI
			),

    // Mirrored/optimized 참신세벌식 v18. CH_* identities are logical source
    // positions for the unchanged composer. Space and center symbols stay put.
    // Only the infrequent ㅠ/ㅆ key crosses the mirrored hand groups.
    [_HANGUL] = LAYOUT(
            CH_P    , CH_O    , CH_I    , CH_U    , CH_Y    ,                   CH_V    , CH_R    , CH_W    , CH_E    , CH_X,
            CH_SEMI , CH_COMMA, CH_K    , CH_J    , CH_H    ,                   CH_G    , CH_F    , CH_D    , KC_SPC  , CH_A,
            CH_DOT  , CH_N    , CH_Q    , CH_M    , CH_SLASH, KC_CIRC , KC_AT   , CH_C    , CH_T    , CH_B    , CH_S    , CH_Z,
            _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
            ),

    // taja raw-position mode. No firmware composition or synthetic taps.
    // The literal QWERTY keycodes identify the 29 Hangul positions.
    [_PRACTICE] = LAYOUT(
            KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                      KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
            KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                      KC_H,    KC_J,    KC_K,    KC_SPC,  KC_SCLN,
            KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_CIRC, KC_AT,   KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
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
			_______, _______, _______, _______, ADJUST,  _______, CH_PRACTICE, _______, _______, _______, _______, _______
			),

	[_ADJUST] = LAYOUT(
			KC_MUTE, KC_BRID, KC_BRIU, KC_MPLY, DM_RSTP,                   KC_INS,  KC_F7,   KC_F8,   KC_F9,   KC_F12,
			KC_MRWD, KC_VOLD, KC_VOLU, KC_MFFD, DM_REC2,                   KC_CAPS, KC_F4,   KC_F5,   KC_F6,   KC_F11,
			_______, _______, _______, _______, DM_REC1, _______, _______, KC_DEL,  KC_F1,   KC_F2,   KC_F3,   KC_F10,
			_______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
			),
};

// Logical source positions and English keycodes at their new physical locations.
static const char cham_positions[] PROGMEM = "qwertyuiopasdfghjk;zxcvbnm,./";
static const uint16_t cham_shortcuts[] PROGMEM = {
    KC_Y, KC_L, KC_G, KC_M, KC_H, KC_CIRC, KC_F, KC_O, KC_U, KC_B,
    KC_D, KC_C, KC_T, KC_A, KC_J, KC_NO, KC_N, KC_E, KC_R,
    KC_P, KC_V, KC_Q, KC_Z, KC_K, KC_X, KC_S, KC_I, KC_W, KC_AT
};
_Static_assert(sizeof(cham_positions) - 1 == CH_SLASH - CH_Q + 1, "position table mismatch");
_Static_assert(sizeof(cham_shortcuts) / sizeof(cham_shortcuts[0]) == CH_SLASH - CH_Q + 1, "shortcut table mismatch");

static cham_t cham;
static uint32_t cham_held_shortcuts;
static bool cham_consumed_backspace;
static uint16_t cham_backspace_timer;
static uint16_t cham_backspace_interval;

typedef struct {
    uint8_t mods, weak, oneshot;
} cham_mods_t;

// The generated two-set stream owns Shift (e.g. ㄲ = Shift+R).
// Temporarily clear held modifiers, and restore them for normal QMK processing.
static cham_mods_t cham_unmod(void) {
    cham_mods_t saved = {get_mods(), get_weak_mods(), get_oneshot_mods()};
    clear_mods();
    clear_weak_mods();
    clear_oneshot_mods();
    send_keyboard_report();
    return saved;
}
static void cham_restore(cham_mods_t saved, bool keep_oneshot) {
    set_mods(saved.mods);
    set_weak_mods(saved.weak);
    if (keep_oneshot) set_oneshot_mods(saved.oneshot);
    send_keyboard_report();
}
static uint8_t cham_mod_mask(void) {
    return get_mods() | get_weak_mods() | get_oneshot_mods();
}
static void cham_tap(uint16_t key) {
    tap_code16_delay(key, CHAM_TAP_MS);
    wait_ms(CHAM_TAP_MS);
}
static void cham_emit(char key) {
    uint16_t kc;
    if (key >= 'a' && key <= 'z') kc = KC_A + key - 'a';
    else if (key >= 'A' && key <= 'Z') kc = S(KC_A + key - 'A');
    else if (key == '\b') kc = KC_BSPC;
    else if (key == ' ') kc = KC_SPC;
    else if (key == '.') kc = KC_DOT;
    else return;
    cham_tap(kc);
}
static void cham_boundary(void) {
    if (cham.pending && !cham.visible) {
        cham_mods_t mods = cham_unmod();
        cham_finish(&cham);
        cham_restore(mods, true);
    } else {
        cham_finish(&cham);
    }
}
static bool cham_modifier_or_layer(uint16_t keycode) {
    switch (keycode) {
        case KC_LCTL: case KC_LSFT: case KC_LALT: case KC_LGUI:
        case KC_RCTL: case KC_RSFT: case KC_RALT: case KC_RGUI:
        case OS_LGUI: case OS_LALT: case OS_LCTL: case OS_LSFT:
        case OS_RGUI: case OS_RALT: case OS_RCTL: case OS_RSFT:
        case LOWER: case RAISE: case ADJUST:
            return true;
        default:
            return false;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    bool pressed = record->event.pressed;
    if (keycode == CH_LANG || keycode == CH_SYNC || keycode == CH_PRACTICE) {
        if (pressed) {
            const bool korean = layer_state_is(_HANGUL);
            const bool practice = layer_state_is(_PRACTICE);
            // SYNC deliberately discards pending input if the host may be in
            // a different input source. Other transitions finish it first.
            if (keycode == CH_SYNC) cham_reset(&cham);
            else cham_boundary();
            cham_consumed_backspace = false;
            caps_word_off();

            bool switch_host = false;
            if (keycode == CH_PRACTICE) {
                // Practice always needs the host's English input source.
                reset_oneshot_layer();
                layer_off(_HANGUL);
                if (practice) layer_off(_PRACTICE);
                else layer_on(_PRACTICE);
                switch_host = korean;
            } else if (keycode == CH_LANG) {
                // LANG also provides a one-key escape from practice to Korean.
                layer_off(_PRACTICE);
                if (korean) layer_off(_HANGUL);
                else layer_on(_HANGUL);
                switch_host = true;
            } else {
                // From practice, SYNC only exits to English; otherwise toggle
                // the firmware's Hangul state to match the host.
                layer_off(_PRACTICE);
                if (!practice) layer_invert(_HANGUL);
            }

            if (switch_host) {
                cham_mods_t mods = cham_unmod();
                cham_tap(CHAM_LANG_KEY);
                cham_restore(mods, false);
                wait_ms(40);
            }
        }
        return false;
    }

    if (keycode >= CH_Q && keycode <= CH_SLASH) {
        uint8_t i = keycode - CH_Q;
        uint32_t bit = (uint32_t)1 << i;
        uint16_t shortcut = pgm_read_word(&cham_shortcuts[i]);
        if (!pressed) {
            // Release the same key even if modifiers changed while held.
            if (cham_held_shortcuts & bit) {
                cham_held_shortcuts &= ~bit;
                if (shortcut != KC_NO) unregister_code16(shortcut);
            }
            return false;
        }
        uint8_t mods = cham_mod_mask();
        if (mods & (MOD_MASK_CTRL | MOD_MASK_ALT | MOD_MASK_GUI)) {
            cham_boundary();
            cham_held_shortcuts |= bit;
            if (shortcut != KC_NO) register_code16(shortcut);
            return false;
        }
        cham_mods_t saved = cham_unmod();
        cham_key(&cham, pgm_read_byte(&cham_positions[i]), mods & MOD_MASK_SHIFT);
        cham_restore(saved, false);
        return false;
    }

    if (keycode == KC_BSPC) {
        if (!pressed && cham_consumed_backspace) {
            cham_consumed_backspace = false;
            return false;
        }
        if (pressed && layer_state_is(_HANGUL) && !cham_mod_mask()) {
            cham_mods_t saved = cham_unmod();
            cham_consumed_backspace = cham_backspace(&cham);
            cham_restore(saved, false);
            if (cham_consumed_backspace) {
                cham_backspace_timer = timer_read();
                cham_backspace_interval = 400;
                return false;
            }
        }
        // Modified backspace (including Shift+Backspace -> Delete) remains QMK.
    }

    if (pressed && layer_state_is(_HANGUL) && !cham_modifier_or_layer(keycode)
        && !(keycode == TMUX_ADJ && !record->tap.count)) {
        cham_boundary();
    }

    switch (keycode) {
        case TMUX_ADJ:
            // LT() can only tap basic keycodes, so send Ctrl+B ourselves on tap.
            if (record->tap.count && pressed) {
                tap_code16(TMUX);
                return false;
            }
            break;
    }
    return true;
}

// Preserve held Backspace behavior even if its initial press was handled by
// the composer instead of QMK's normal USB hold.
void matrix_scan_user(void) {
    if (!cham_consumed_backspace || !layer_state_is(_HANGUL)
        || timer_elapsed(cham_backspace_timer) < cham_backspace_interval) return;
    cham_backspace_timer = timer_read();
    cham_backspace_interval = 60;
    if (cham_mod_mask()) return;
    cham_mods_t mods = cham_unmod();
    if (!cham_backspace(&cham)) cham_tap(KC_BSPC);
    cham_restore(mods, false);
}

const key_override_t del_key_override = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL);
const key_override_t *key_overrides[] = {
	&del_key_override,
};
