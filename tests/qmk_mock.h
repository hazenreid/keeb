/* Minimal QMK API stand-in for host-side mode/shortcut tests only. */
#ifndef QMK_MOCK_H
#define QMK_MOCK_H
#include <stdbool.h>
#include <stdint.h>
#include <assert.h>
#define PROGMEM
#define MATRIX_ROWS 1
#define MATRIX_COLS 44
#define LAYOUT(...) {{__VA_ARGS__}}
#define SAFE_RANGE 0x5000
#define OSL(x) (0x1000+(x))
#define MO(x) (0x2000+(x))
#define LT(x,y) (0x3000+((x)<<8)+(y))
#define C(x) (0x4000+(x))
#define MOD_MASK_CTRL 1
#define MOD_MASK_ALT 2
#define MOD_MASK_GUI 4
#define MOD_MASK_SHIFT 8
#define _______ 1
enum { KC_A = 4, KC_B, KC_C, KC_D, KC_E, KC_F, KC_G, KC_H, KC_I, KC_J, KC_K, KC_L, KC_M, KC_N, KC_O, KC_P, KC_Q, KC_R, KC_S, KC_T, KC_U, KC_V, KC_W, KC_X, KC_Y, KC_Z, DM_PLY1, DM_PLY2, DM_REC1, DM_REC2, DM_RSTP, KC_0, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_AMPR, KC_ASTR, KC_AT, KC_BRID, KC_BRIU, KC_BSLS, KC_BSPC, KC_CAPS, KC_CIRC, KC_COLN, KC_COMM, KC_DEL, KC_DLR, KC_DOT, KC_DOWN, KC_DQT, KC_END, KC_ENT, KC_EQL, KC_ESC, KC_EXLM, KC_F1, KC_F10, KC_F11, KC_F12, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_GRV, KC_GT, KC_HASH, KC_HOME, KC_INS, KC_LBRC, KC_LCBR, KC_LEFT, KC_LPRN, KC_LT, KC_MFFD, KC_MINS, KC_MPLY, KC_MRWD, KC_MUTE, KC_NO, KC_PERC, KC_PGDN, KC_PGUP, KC_PIPE, KC_PLUS, KC_QUES, KC_QUOT, KC_RBRC, KC_RCBR, KC_RGHT, KC_RPRN, KC_SCLN, KC_SLSH, KC_SPC, KC_TAB, KC_TILD, KC_UNDS, KC_UP, KC_VOLD, KC_VOLU, OS_LALT, OS_LCTL, OS_LGUI, OS_LSFT, OS_RALT, OS_RCTL, OS_RGUI };
typedef struct { struct { bool pressed; } event; struct { uint8_t count; } tap; } keyrecord_t;
typedef uint16_t key_override_t;
#define ko_make_basic(m,k,r) (r)
#define pgm_read_word(p) (*(p))
static uint32_t mock_layers = 1;
static uint8_t mock_mods, mock_weak, mock_oneshot;
static uint16_t mock_tapped, mock_registered, mock_unregistered;
static unsigned mock_taps, mock_resets;
static bool layer_state_is(uint8_t n) { return (mock_layers >> n) & 1; }
static void layer_on(uint8_t n) { mock_layers |= (uint32_t)1 << n; }
static void layer_off(uint8_t n) { mock_layers &= ~((uint32_t)1 << n); }
static void layer_invert(uint8_t n) { mock_layers ^= (uint32_t)1 << n; }
static uint8_t get_mods(void) { return mock_mods; }
static uint8_t get_weak_mods(void) { return mock_weak; }
static uint8_t get_oneshot_mods(void) { return mock_oneshot; }
static void clear_mods(void) { mock_mods = 0; }
static void clear_weak_mods(void) { mock_weak = 0; }
static void clear_oneshot_mods(void) { mock_oneshot = 0; }
static void set_mods(uint8_t n) { mock_mods = n; }
static void set_weak_mods(uint8_t n) { mock_weak = n; }
static void send_keyboard_report(void) {}
static void caps_word_off(void) {}
static void reset_oneshot_layer(void) { mock_resets++; }
static void tap_code16_delay(uint16_t k, uint16_t delay) { (void)delay; mock_tapped = k; mock_taps++; assert(!(mock_mods | mock_weak | mock_oneshot)); }
static void tap_code16(uint16_t k) { mock_tapped = k; mock_taps++; }
static void wait_ms(uint16_t n) { (void)n; }
static void register_code16(uint16_t k) { mock_registered = k; }
static void unregister_code16(uint16_t k) { mock_unregistered = k; }
#endif
