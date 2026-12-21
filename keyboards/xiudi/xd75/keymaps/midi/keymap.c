// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

#define _ML 0

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
#if defined(MIDI_ENABLE) && defined(MIDI_ADVANCED)
    [_ML] = LAYOUT_ortho_5x15(
        MI_Gs1, MI_A1,  MI_As1, MI_B1,  MI_C2,  MI_Cs2, MI_D2,  MI_Ds2, MI_E2,  MI_F2,  MI_Fs2, MI_G2,  MI_Gs2, MI_A2,  MI_As2,
        MI_Ds1, MI_E1,  MI_F1,  MI_Fs1, MI_G1,  MI_Gs1, MI_A1,  MI_As1, MI_B1,  MI_C2,  MI_Cs2, MI_D2,  MI_Ds2, MI_E2,  MI_F2,
        MI_As,  MI_B,   MI_C1,  MI_Cs1, MI_D1,  MI_Ds1, MI_E1,  MI_F1,  MI_Fs1, MI_G1,  MI_Gs1, MI_A1,  MI_As1, MI_B1,  MI_C2,
        MI_F,   MI_Fs,  MI_G,   MI_Gs,  MI_A,   MI_As,  MI_B,   MI_C1,  MI_Cs1, MI_D1,  MI_Ds1, MI_E1,  MI_F1,  MI_Fs1, MI_G1,
        MI_C,   MI_Cs,  MI_D,   MI_Ds,  MI_E,   MI_F,   MI_Fs,  MI_G,   MI_Gs,  MI_A,   MI_As,  MI_B,   MI_C1,  MI_Cs1, MI_D1
    )
#endif
};
