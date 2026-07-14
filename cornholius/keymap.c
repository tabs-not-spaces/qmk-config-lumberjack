/* Copyright 2026 Ben (tabs-not-spaces)
 *
 * Lumberjack (QMK) keymap mirroring the Cornholius (ZMK) layout.
 *
 * The Cornholius is a 4x12 (48 key) board. The Lumberjack is a 5x12 (60 key)
 * board - the only physical difference being the extra top number row. This
 * keymap therefore keeps the Lumberjack's physical number row exactly as-is on
 * row 0 and drops the entire Cornholius layout onto rows 1-4. Because the
 * Cornholius reaches numbers via the RSE layer, those numbers are duplicated
 * against the physical number row - this is intentional.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 */

#include QMK_KEYBOARD_H

// -------------------------------------------------------------------------
// LED indicators
//   LED1 (C5) = left  LED, LED2 (C4) = right LED  (swap here if reversed)
//   Behaviour (per-LED, combined):
//     * left  LED: flashes on lower / FUN / ARW / UTL (or lower+raise);
//                  otherwise lit solid while any LEFT-hand key is held
//     * right LED: flashes on raise / FUN / ARW / UTL (or lower+raise);
//                  otherwise lit solid while any RIGHT-hand key is held
//   Matrix split: cols 0-4 = left hand, cols 5-9 = right hand.
//   Set LED_ACTIVE_LOW to 1 if your LEDs light when the pin is pulled low.
// -------------------------------------------------------------------------
#define LED_LEFT       LED1
#define LED_RIGHT      LED2
#define LED_ACTIVE_LOW 0
#define LED_FLASH_MS   150 // half-period of the layer flash

// Matrix column masks: cols 0-4 are the left hand, cols 5-9 the right hand.
#define LEFT_COL_MASK  0x001F
#define RIGHT_COL_MASK 0x03E0

static inline void led_write(pin_t pin, bool on) {
#if LED_ACTIVE_LOW
    gpio_write_pin(pin, !on);
#else
    gpio_write_pin(pin, on);
#endif
}

// True while any key on the given side (column mask) is held, read straight
// from the matrix so it stays solid during typing.
static bool side_key_down(matrix_row_t col_mask) {
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        if (matrix_get_row(row) & col_mask) {
            return true;
        }
    }
    return false;
}

enum layers {
    _QWE = 0, // qwerty / default
    _LWR,     // lower  (symbols)
    _RSE,     // raise  (numbers / nav)
    _FUN,     // function keys
    _ARW,     // arrows
    _UTL      // utilities
};

enum custom_keycodes {
    BSP_DEL = SAFE_RANGE, // tap: Backspace, Shift: Delete   (mod-morph)
    VOL_MRP,              // tap: Volume Up, Shift: Volume Down (mod-morph)
    PND_DLR               // tap: $, Shift: GBP pound sign     (mod-morph)
};

enum tap_dances {
    TD_ESC_EXIT // tap: Esc, double tap: Alt+F4
};

// -------------------------------------------------------------------------
// Keymap
// -------------------------------------------------------------------------
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* QWERTY (default)
 * Row 0 keeps the Lumberjack's physical number row. Rows 1-4 are the
 * Cornholius default layer.
 * ,-----------------------------------------------------------------------------------.
 * |  `  |  1  |  2  |  3  |  4  |  5  |  6  |  7  |  8  |  9  |  0  | Bsp/Del |
 * | Tab |  Q  |  W  |  E  |  R  |  T  |  Y  |  U  |  I  |  O  |  P  |  Del  |
 * | Ctl |  A  |  S  |  D  |  F  |  G  |  H  |  J  |  K  |  L  |  ;  |  ' |
 * | Sft |  Z  |  X  |  C  |  V  |  B  |  N  |  M  |  ,  |  .  |  /  | Esc/Exit |
 * |     |     |     | Alt | LWR | Spc/ARW | Ent/FUN | RSE | GUI |     |     | Vol |
 * `-----------------------------------------------------------------------------------'
 */
[_QWE] = LAYOUT_ortho_5x12(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,          KC_5,               KC_6,               KC_7,        KC_8,     KC_9,    KC_0,    BSP_DEL,
    KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,          KC_T,               KC_Y,               KC_U,        KC_I,     KC_O,    KC_P,    KC_DEL,
    KC_LCTL, KC_A,    KC_S,    KC_D,    KC_F,          KC_G,               KC_H,               KC_J,        KC_K,     KC_L,    KC_SCLN, KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,          KC_B,               KC_N,               KC_M,        KC_COMM,  KC_DOT,  KC_SLSH, TD(TD_ESC_EXIT),
    KC_NO,   KC_NO,   KC_NO,   KC_LALT, MO(_LWR),      LT(_ARW, KC_SPC),   LT(_FUN, KC_ENT),   MO(_RSE),    KC_RGUI,  KC_NO,   KC_NO,   VOL_MRP
),

/* LWR (lower / symbols) - top row transparent (physical numbers show through) */
[_LWR] = LAYOUT_ortho_5x12(
    _______,      _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    LSFT(KC_TAB), KC_EXLM, KC_AT,   KC_HASH, PND_DLR, KC_PERC,   KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_DEL,
    _______,      _______, _______, _______, _______, _______,   _______, _______, KC_LCBR, KC_RCBR, KC_MINS, KC_EQL,
    _______,      _______, _______, _______, _______, _______,   _______, _______, KC_LBRC, KC_RBRC, KC_BSLS, KC_GRV,
    _______,      _______, _______, _______, _______, _______,   _______, MO(_UTL),_______, _______, _______, _______
),

/* RSE (raise / numbers + nav) - top row transparent */
[_RSE] = LAYOUT_ortho_5x12(
    _______, _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    KC_HOME, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,      KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    _______,
    KC_END,  _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______
),

/* FUN (function keys) - top row transparent */
[_FUN] = LAYOUT_ortho_5x12(
    _______, _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    KC_NO,   KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_NO,     KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
    KC_NO,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_NO,     KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
    KC_NO,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_NO,     KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,     KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO
),

/* ARW (arrows / nav) - top row transparent */
[_ARW] = LAYOUT_ortho_5x12(
    _______,        _______,        _______, _______,        _______,        _______,             _______, _______, _______, _______, _______, _______,
    LCTL(KC_LEFT),  LALT(KC_LEFT),  KC_UP,   LALT(KC_RGHT),  LCTL(KC_RGHT),  LALT(LCTL(KC_T)),    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
    KC_NO,          KC_LEFT,        KC_DOWN, KC_RGHT,        LCTL(LALT(KC_F)),KC_NO,               KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
    KC_NO,          KC_NO,          KC_NO,   KC_NO,          KC_NO,          KC_NO,               KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
    KC_NO,          KC_NO,          KC_NO,   KC_NO,          KC_NO,          KC_NO,               KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO
),

/* UTL (utilities) - Bluetooth keys from ZMK are wired no-ops here; reset/boot kept.
 * top row transparent */
[_UTL] = LAYOUT_ortho_5x12(
    _______, _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,     KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   QK_BOOT,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,     KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   QK_RBT,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,     KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,     KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_X
)

};

// -------------------------------------------------------------------------
// Tap dance: Esc (single) / Alt+F4 (double)
// -------------------------------------------------------------------------
static void dance_esc_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        register_code(KC_ESC);
    } else {
        register_code16(LALT(KC_F4));
    }
}

static void dance_esc_reset(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        unregister_code(KC_ESC);
    } else {
        unregister_code16(LALT(KC_F4));
    }
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_ESC_EXIT] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, dance_esc_finished, dance_esc_reset)
};

// -------------------------------------------------------------------------
// Mod-morphs (Shift-aware) reproducing the ZMK behavior-mod-morph nodes.
// The triggering Shift is temporarily removed so the morphed key is clean.
// -------------------------------------------------------------------------
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static bool del_registered = false;

    switch (keycode) {
        case BSP_DEL: // Backspace, or Delete while Shift held
            if (record->event.pressed) {
                if (get_mods() & MOD_MASK_SHIFT) {
                    uint8_t mods = get_mods();
                    del_registered = true;
                    del_mods(MOD_MASK_SHIFT);
                    register_code(KC_DEL);
                    set_mods(mods);
                } else {
                    register_code(KC_BSPC);
                }
            } else {
                if (del_registered) {
                    del_registered = false;
                    unregister_code(KC_DEL);
                } else {
                    unregister_code(KC_BSPC);
                }
            }
            return false;

        case VOL_MRP: // Volume Up, or Volume Down while Shift held
            if (record->event.pressed) {
                uint8_t mods = get_mods();
                if (mods & MOD_MASK_SHIFT) {
                    del_mods(MOD_MASK_SHIFT);
                    tap_code(KC_VOLD);
                    set_mods(mods);
                } else {
                    tap_code(KC_VOLU);
                }
            }
            return false;

        case PND_DLR: // $, or GBP pound (Alt+0163) while Shift held
            if (record->event.pressed) {
                uint8_t mods = get_mods();
                if (mods & MOD_MASK_SHIFT) {
                    del_mods(MOD_MASK_SHIFT);
                    // Windows Alt-code for the pound sign, matching the ZMK macro.
                    register_code(KC_LALT);
                    tap_code(KC_KP_0);
                    tap_code(KC_KP_1);
                    tap_code(KC_KP_6);
                    tap_code(KC_KP_3);
                    unregister_code(KC_LALT);
                    set_mods(mods);
                } else {
                    tap_code16(KC_DLR);
                }
            }
            return false;
    }
    return true;
}

// -------------------------------------------------------------------------
// LED indicator driver
// -------------------------------------------------------------------------
void matrix_scan_user(void) {
    bool lower = IS_LAYER_ON(_LWR);
    bool raise = IS_LAYER_ON(_RSE);
    bool other = IS_LAYER_ON(_FUN) || IS_LAYER_ON(_ARW) || IS_LAYER_ON(_UTL);
    bool phase = (timer_read() / LED_FLASH_MS) & 1;

    bool left_flash  = other || lower;
    bool right_flash = other || raise;

    // Left LED: flash for its layers, else solid while a left-hand key is held.
    led_write(LED_LEFT, left_flash ? phase : side_key_down(LEFT_COL_MASK));
    // Right LED: flash for its layers, else solid while a right-hand key is held.
    led_write(LED_RIGHT, right_flash ? phase : side_key_down(RIGHT_COL_MASK));
}
