#include QMK_KEYBOARD_H
#include "vial.h"
#include "dynamic_keymap.h"
#include "via.h"

/* Layout order (35 entries): 3 rows x 10 keys, then 4 thumbs (L outer, L inner,
 * R inner, R outer), then the EC11 push switch (matrix row 3, col 2). */
enum layers { _BASE, _NUM, _NAV, _SYM };

#define ENT_NUM LT(_NUM, KC_ENT)  /* matrix 3,4: tap Enter, hold NUM */
#define SPC_NAV LT(_NAV, KC_SPC)  /* matrix 3,5: tap Space, hold NAV */
#define BSP_SYM LT(_SYM, KC_BSPC) /* matrix 3,6: tap Backspace, hold SYM */

/* Vial keeps combos in EEPROM (edit them in the Vial GUI). On first boot after a
 * fresh flash / EEPROM reset, load these defaults once. */
#define COMBO_SEED_MAGIC 0x4C434331UL
static void seed_combos(void) {
    static const vial_combo_entry_t defaults[] = {
        {{KC_Q, KC_W, KC_E, KC_NO},  KC_ESC},
        {{KC_Q, KC_W, KC_NO, KC_NO}, KC_TAB},
        {{KC_G, KC_H, KC_NO, KC_NO}, KC_CAPS},
        {{KC_O, KC_P, KC_NO, KC_NO}, KC_BSPC},
        {{KC_L, KC_SCLN, KC_NO, KC_NO}, KC_ENT},
    };
    for (uint8_t i = 0; i < ARRAY_SIZE(defaults); i++) {
        dynamic_keymap_set_combo(i, &defaults[i]);
    }
    vial_init(); /* reload combos from EEPROM into RAM */
}

/* Every new build has a new ID, so Vial wipes its stored combos on first boot.
 * Note that here, before the wipe, so the defaults get loaded again. */
static bool vial_will_reset = false;
void via_init_kb(void) {
    vial_will_reset = !via_eeprom_is_valid();
}

void keyboard_post_init_user(void) {
    if (vial_will_reset || eeconfig_read_user() != COMBO_SEED_MAGIC) {
        seed_combos();
        eeconfig_update_user(COMBO_SEED_MAGIC);
    }
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
                                   KC_LSFT, ENT_NUM, SPC_NAV, BSP_SYM,
        KC_MUTE
    ),
    [_NUM] = LAYOUT(
        KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,
        KC_ESC,  KC_TAB,  KC_LCTL, KC_LALT, KC_LGUI, KC_MINS, KC_EQL,  KC_LBRC, KC_RBRC, KC_QUOT,
        KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC, KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN,
                                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_MUTE
    ),
    [_NAV] = LAYOUT(
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,
        KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, KC_NO,   KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_NO,
        QK_BOOT, KC_F11,  KC_F12,  KC_NO,   KC_NO,   KC_HOME, KC_PGDN, KC_PGUP, KC_END,  KC_DEL,
                                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_MUTE
    ),
    [_SYM] = LAYOUT(
        KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC, KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN,
        KC_GRV,  KC_TILD, KC_PIPE, KC_BSLS, KC_SLSH, KC_MINS, KC_EQL,  KC_PLUS, KC_UNDS, KC_QUOT,
        KC_LBRC, KC_RBRC, KC_LCBR, KC_RCBR, KC_LT,   KC_GT,   KC_COLN, KC_DQUO, KC_QUES, KC_SCLN,
                                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_MUTE
    ),
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [_NUM]  = { ENCODER_CCW_CW(KC_PGDN, KC_PGUP) },
    [_NAV]  = { ENCODER_CCW_CW(KC_BRID, KC_BRIU) },
    [_SYM]  = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
};
#endif
