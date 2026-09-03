// Copyright 2026 Bryce Campbell
// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

// Layer 0: numpad. Hold the bottom-left key for layer 1 (F-keys + media).
// S1 is top-left; keys read left-to-right, top-to-bottom like the board.

// Bottom-left key: tap = 0, hold = momentary fn, double-tap = latch
// the next layer (num > fn > sys > mac > num) - same cycle as the
// wireless build, with the display naming the layer you land on.
enum { TD_CYCLE = 0 };
static bool td_cycle_held = false;

static void td_cycle_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        if (state->pressed) {
            layer_on(1);
            td_cycle_held = true;
        } else {
            tap_code(KC_P0);
        }
    } else if (state->count >= 2) {
        layer_move((get_highest_layer(layer_state | default_layer_state) + 1) % 4);
    }
}

static void td_cycle_reset(tap_dance_state_t *state, void *user_data) {
    if (td_cycle_held) {
        layer_off(1);
        td_cycle_held = false;
    }
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_CYCLE] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, td_cycle_finished, td_cycle_reset),
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_ortho_4x4(
        KC_P7,   KC_P8,   KC_P9,   KC_PSLS,
        KC_P4,   KC_P5,   KC_P6,   KC_PAST,
        KC_P1,   KC_P2,   KC_P3,   KC_PMNS,
        TD(TD_CYCLE), LT(3, KC_PDOT), KC_PENT, KC_PPLS
    ),
    [1] = LAYOUT_ortho_4x4(
        KC_F7,   KC_F8,   KC_F9,           KC_VOLU,
        KC_F4,   KC_F5,   KC_F6,           KC_VOLD,
        KC_F1,   KC_F2,   KC_F3,           KC_MUTE,
        TD(TD_CYCLE), KC_MPRV, KC_MPLY,    LT(2, KC_MNXT)
    ),
    [2] = LAYOUT_ortho_4x4(
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        QK_BOOT, QK_RBT,  XXXXXXX, XXXXXXX,
        TD(TD_CYCLE), XXXXXXX, _______, _______
    ),
    [3] = LAYOUT_ortho_4x4(
        G(KC_X),    G(KC_C),    G(KC_V),   G(KC_Z),
        G(KC_A),    G(KC_F),    G(KC_T),   G(KC_W),
        G(S(KC_3)), G(S(KC_4)), G(KC_SPC), C(G(KC_Q)),
        TD(TD_CYCLE), _______,  XXXXXXX,   XXXXXXX
    )
};
