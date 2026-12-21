#include QMK_KEYBOARD_H

#define _ML 0

#define _______ KC_TRNS

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    #if defined(MIDI_ENABLE) && defined(MIDI_ADVANCED)
    [_ML] = LAYOUT_ortho_3x10(
        MI_As, MI_B,  MI_C1, MI_Cs1, MI_D1, MI_Ds1, MI_E1, MI_F1,  MI_Fs1, MI_G1,
        MI_F,  MI_Fs, MI_G,   MI_Gs,  MI_A, MI_As,   MI_B,   MI_C1,  MI_Cs1, MI_D1,
        MI_C,  MI_Cs, MI_D,   MI_Ds,   MI_E,   MI_F,    MI_Fs,  MI_G,     MI_Gs,   MI_A
    )
    #endif
};
