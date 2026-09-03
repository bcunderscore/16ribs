// Copyright 2026 Bryce Campbell
// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

// Starting map - remap live in Vial. 4 layers reserved.


// CYCLE latches the next layer (num > fn > sys > mac > num). Compiled
// default leaves it unbound; wire it up once in Vial's Tap Dance tab
// (e.g. double-tap of the bottom-left key) and it lives in EEPROM.
enum custom_keycodes { KC_CYCLE = QK_KB_0 };

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == KC_CYCLE && record->event.pressed) {
        layer_move((get_highest_layer(layer_state | default_layer_state) + 1) % 4);
        return false;
    }
    return true;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_ortho_4x4(
        KC_P7,        KC_P8,   KC_P9,   KC_PSLS,
        KC_P4,        KC_P5,   KC_P6,   KC_PAST,
        KC_P1,        KC_P2,   KC_P3,   KC_PMNS,
        LT(1, KC_P0), LT(3, KC_PDOT), KC_PENT, KC_PPLS
    ),
    [1] = LAYOUT_ortho_4x4(
        KC_F7,   KC_F8,   KC_F9,           KC_VOLU,
        KC_F4,   KC_F5,   KC_F6,           KC_VOLD,
        KC_F1,   KC_F2,   KC_F3,           KC_MUTE,
        _______, KC_MPRV, KC_MPLY,         LT(2, KC_MNXT)
    ),
    // sys: the BT row is wireless-only, so it's empty here; bootloader
    // and reset land on the same keys as the ZMK build
    [2] = LAYOUT_ortho_4x4(
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        QK_BOOT, QK_RBT,  XXXXXXX, XXXXXXX,
        _______, XXXXXXX, _______, _______
    ),
    // mac: identical to the wireless build
    [3] = LAYOUT_ortho_4x4(
        G(KC_X),    G(KC_C),    G(KC_V),   G(KC_Z),
        G(KC_A),    G(KC_F),    G(KC_T),   G(KC_W),
        G(S(KC_3)), G(S(KC_4)), G(KC_SPC), C(G(KC_Q)),
        _______,    _______,    XXXXXXX,   XXXXXXX
    )
};
