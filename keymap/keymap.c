#include QMK_KEYBOARD_H

enum my_layers {
	_BASE,
	_LOWER,
	_RAISE,
	_ADJUST,
	_MEDIA,
};

#define LOWER    OSL(_LOWER)
#define RAISE    OSL(_RAISE)
#define MEDIA_TOGGLE TG(_MEDIA)
#define TMUX_ADJ LT(_ADJUST, KC_B) // tap: Ctrl+B (tmux prefix), hold: ADJUST
#define LANG_ADJ LT(_ADJUST, KC_SPC) // tap: Ctrl+Space, hold: ADJUST
#define LANG     C(KC_SPC) // macOS: select previous input source
#define TMUX     C(KC_B)


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
	[_BASE] = LAYOUT(
			KC_B,    KC_U,    KC_O,    KC_F,    KC_NO,                      KC_NO,   KC_M,    KC_L,    KC_P,    KC_X,
			KC_R,    KC_I,    KC_E,    KC_N,    KC_NO,                      KC_NO,   KC_A,    KC_T,    KC_SPC,  KC_D,
			KC_W,    KC_K,    KC_Y,    KC_S,    KC_NO,   _______, _______, KC_NO,   KC_H,    KC_V,    KC_C,    KC_G,
			OS_LGUI, OS_LALT, OS_LCTL, OS_LSFT, LOWER,   KC_NO,   KC_NO,   RAISE,   OS_LSFT, OS_RCTL, OS_RALT, OS_RGUI
			),

	[_LOWER] = LAYOUT(
			KC_HASH, KC_LBRC, KC_MINS, KC_RBRC, KC_NO,                      KC_NO,   KC_7,    KC_8,    KC_9,    KC_TILD,
			KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_NO,                      KC_NO,   KC_4,    KC_5,    KC_6,    KC_ASTR,
			KC_TAB,  KC_BSPC, KC_ESC,  KC_ENT,  KC_NO,   _______, _______, KC_NO,   KC_1,    KC_2,    KC_3,    KC_0,
			_______, _______, _______, _______, _______, _______, _______, TMUX_ADJ,_______, _______, _______, _______
			),

	[_RAISE] = LAYOUT(
			KC_QUES, KC_LT,   KC_GT,   KC_Q,    KC_NO,                      KC_NO,   KC_AMPR, KC_EQL,  KC_QUOT, KC_CIRC,
			KC_Z,    KC_LPRN, KC_RPRN, KC_J,    KC_NO,                      KC_NO,   KC_UNDS, KC_DOT,  KC_DQT,  KC_COMM,
			KC_EXLM, KC_LCBR, KC_RCBR, KC_SCLN, KC_NO,   _______, _______, KC_NO,   KC_COLN, KC_BSLS, KC_SLSH, KC_PIPE,
			_______, _______, _______, _______, LANG_ADJ,_______, _______, _______, _______, _______, _______, _______
			),

	[_ADJUST] = LAYOUT(
			KC_NO,   KC_PLUS, KC_DLR,  KC_PERC, KC_NO,                      KC_INS,  KC_F7,   KC_F8,   KC_F9,   KC_F12,
			KC_HOME, KC_PGDN, KC_PGUP, KC_END,  KC_NO,                      KC_CAPS, KC_F4,   KC_F5,   KC_F6,   KC_F11,
			KC_NO,   KC_GRV,  KC_AT,   MEDIA_TOGGLE,KC_NO,   _______, _______, KC_DEL,  KC_F1,   KC_F2,   KC_F3,   KC_F10,
			_______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
			),

	[_MEDIA] = LAYOUT(
			KC_MUTE, KC_BRID, KC_BRIU, KC_MPLY, KC_NO,                      KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
			KC_MRWD, KC_VOLD, KC_VOLU, KC_MFFD, KC_NO,                      KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
			KC_NO,   KC_NO,   KC_NO,   MEDIA_TOGGLE,KC_NO,   _______, _______, KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
			_______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
			),
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
	switch (keycode) {
		case TMUX_ADJ:
		case LANG_ADJ:
			// LT() can only tap basic keycodes; send the modified shortcut on tap.
			if (record->tap.count && record->event.pressed) {
				tap_code16(keycode == TMUX_ADJ ? TMUX : LANG);
				return false;
			}
			break;
	}
	return true;
}

const key_override_t del_key_override = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL);
const key_override_t *key_overrides[] = {
	&del_key_override,
};
