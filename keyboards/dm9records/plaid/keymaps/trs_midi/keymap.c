// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "keyboard.h"

#include <avr/interrupt.h>
#include <util/atomic.h>

#define MIDI_TX_PIN C4
#define MIDI_BAUD 31250UL
#define MIDI_BIT_TICKS (F_CPU / (8 * MIDI_BAUD))
#define MIDI_BASE_NOTE 52

_Static_assert(F_CPU % (8 * MIDI_BAUD) == 0, "MIDI bit period must be a whole number of Timer1 ticks");

enum layers {
    NOTES,
    OCTAVES,
    QWERTY,
    SYMBOLS,
    FUNCTIONS,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [NOTES] = LAYOUT_ortho_4x12(
        MI_Ds1, MI_E1,  MI_F1,  MI_Fs1, MI_G1,  MI_Gs1, MI_A1,  MI_As1, MI_B1,  MI_C2,  MI_Cs2, MI_D2,
        MI_As,  MI_B,   MI_C1,  MI_Cs1, MI_D1,  MI_Ds1, MI_E1,  MI_F1,  MI_Fs1, MI_G1,  MI_Gs1, MI_A1,
        MI_F,   MI_Fs,  MI_G,   MI_Gs,  MI_A,   MI_As,  MI_B,   MI_C1,  MI_Cs1, MI_D1,  MI_Ds1, MI_E1,
        MI_C,   MI_Cs,  MI_D,   MI_Ds,  MI_E,   MI_F,   MI_Fs,  MI_G,   MI_Gs,  MI_A,   MI_As,  MO(OCTAVES)
    ),
    [OCTAVES] = LAYOUT_ortho_4x12(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, MI_OCTD, MI_OCTU, _______
    ),
    [QWERTY] = LAYOUT_ortho_4x12(
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,        KC_T,   KC_Y,   KC_U,          KC_I,    KC_O,    KC_P,    KC_BSPC,
        KC_ESC,  KC_A,    KC_S,    KC_D,    KC_F,        KC_G,   KC_H,   KC_J,          KC_K,    KC_L,    KC_SCLN, KC_QUOT,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,        KC_B,   KC_N,   KC_M,          KC_COMM, KC_DOT,  KC_SLSH, KC_ENT,
        KC_LCTL, KC_RALT, KC_LALT, KC_LGUI, MO(SYMBOLS), KC_SPC, KC_SPC, MO(FUNCTIONS), KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT
    ),
    [SYMBOLS] = LAYOUT_ortho_4x12(
        KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC, KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, _______,
        KC_DEL,  _______, _______, _______, _______, _______, _______, KC_UNDS, KC_PLUS, KC_LCBR, KC_RCBR, KC_PIPE,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, KC_HOME, KC_END,  _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
    ),
    [FUNCTIONS] = LAYOUT_ortho_4x12(
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    _______,
        KC_DEL,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_MINS, KC_EQL,  KC_LBRC, KC_RBRC, KC_BSLS,
        KC_CAPS, KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  _______, _______, KC_PGUP, KC_PGDN, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
    ),
};

static int8_t octave_shift;
static uint8_t held_notes[MATRIX_ROWS][MATRIX_COLS]; // Note number + 1; zero means released.
static uint8_t note_holds[128];

static void midi_write_byte(uint8_t data) {
    uint16_t frame = (uint16_t)data << 1; // Start bit, then eight data bits LSB first.

    // Keep interrupts out of the timed bits, but allow them during the stop bit.
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        uint16_t start = TCNT1;
        for (uint16_t deadline = MIDI_BIT_TICKS; deadline <= 9 * MIDI_BIT_TICKS; deadline += MIDI_BIT_TICKS) {
            gpio_write_pin(MIDI_TX_PIN, frame & 1);
            frame >>= 1;
            while ((uint16_t)(TCNT1 - start) < deadline) {
            }
        }
        gpio_write_pin_high(MIDI_TX_PIN);
    }
    wait_us(1000000UL / MIDI_BAUD);
}

static void midi_send_note(uint8_t status, uint8_t note, uint8_t velocity) {
    midi_write_byte(status);
    midi_write_byte(note);
    midi_write_byte(velocity);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == MI_OCTD || keycode == MI_OCTU) {
        if (record->event.pressed) {
            if (keycode == MI_OCTD && octave_shift > -4) {
                --octave_shift;
            } else if (keycode == MI_OCTU && octave_shift < 4) {
                ++octave_shift;
            }
        }
        return false;
    }

    if (keycode < MI_C || keycode > MI_D2) {
        return true;
    }

    uint8_t *held = &held_notes[record->event.key.row][record->event.key.col];
    if (record->event.pressed) {
        uint8_t note = MIDI_BASE_NOTE + (int16_t)(keycode - MI_C) + 12 * octave_shift;
        *held = note + 1;
        if (note_holds[note]++ == 0) {
            midi_send_note(0x90, note, 127);
        }
    } else if (*held) {
        uint8_t note = *held - 1;
        *held = 0;
        if (--note_holds[note] == 0) {
            midi_send_note(0x80, note, 0);
        }
    }
    return false;
}

void platform_setup(void);
void protocol_setup(void);
void protocol_pre_init(void);
void protocol_post_init(void);
void protocol_pre_task(void);
void protocol_keyboard_task(void);
void protocol_post_task(void);

static bool boot_key_held(void) {
    return matrix_is_on(MATRIX_ROWS - 1, 0);
}

int main(void) {
    platform_setup();
    protocol_setup();
    gpio_write_pin_high(MIDI_TX_PIN);
    gpio_set_pin_output(MIDI_TX_PIN);

    keyboard_setup();
    sei();
    keyboard_init();

    // Select the mode from the debounced matrix before starting V-USB.
    matrix_scan();
    wait_ms(30);
    matrix_scan();
    const bool keyboard_mode = boot_key_held();
    default_layer_set((layer_state_t)1 << (keyboard_mode ? QWERTY : NOTES));

    if (keyboard_mode) {
        // Consume the selection press instead of sending Left Ctrl to the host.
        while (boot_key_held()) {
            matrix_scan();
        }
        cli();
        protocol_pre_init();
        protocol_post_init();
    } else {
        TCCR1A = 0;
        TCCR1B = _BV(CS11);
    }

    while (true) {
        if (keyboard_mode) {
            protocol_pre_task();
            protocol_keyboard_task();
            protocol_post_task();
        } else {
            keyboard_task();
        }
        housekeeping_task();
    }
}
