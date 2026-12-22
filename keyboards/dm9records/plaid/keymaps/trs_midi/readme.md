# Plaid TRS MIDI

This keymap is for the 5 V, 16 MHz ATmega328P Plaid with the J3 header below.
It boots in TRS MIDI mode by default. Hold the bottom-left key while
plugging in or resetting, then release it to start USB keyboard mode.
Reset or power-cycle without holding it to return to MIDI mode. The modes
are exclusive; you can leave the TRS cable connected in either mode.
The separate stock keymap is unchanged.

In keyboard mode, the layout is QWERTY with arrows in the bottom right.
Hold the key just left of the two space positions for symbols, or the
key just right of them for numbers, punctuation, and function keys.
In MIDI mode, USB supplies power only; the TRS jack sends on channel 1.

## Wiring

Power off before soldering. These connections are for a **bare TRS jack**
feeding a **MIDI IN**. Check the jack's lugs with a continuity meter; a
switched jack can have extra lugs. Use two separate 220 ohm series resistors
(1/8 W or 1/4 W is fine).

| J3 pad | Signal | TRS Type A |
| --- | --- | --- |
| 1 (square) | +5 V | 220 ohm to ring |
| 2 | PC5/SCL | Leave open |
| 3 | PC4/SDA, repurposed as TX | 220 ohm to tip |
| 4 | GND | Sleeve |

For a Type B receiver, swap tip and ring, or use a Type A-to-B adapter.
Do not connect another I2C device to SDA while running this keymap. The
alternate PC4 tap at R6 is electrically equivalent if confirmed by
continuity; J3 is preferred. For a buffered output, feed PC4 into a
5 V non-inverting buffer and put the tip's 220 ohm resistor on the buffer
output instead of directly on PC4.

## Play

The layout uses the lower four XD75 rows transposed up four semitones.
The row starts are E, A, D, and G from bottom to top, and each row
ascends chromatically to the right. The bottom-left key starts at
MIDI note 52 (E). Hold the bottom-right key and
press the two keys immediately to its left for octave down and up,
respectively. The shift is limited to four octaves in either direction
and resets on power-up. Notes held during a shift release at their
original pitch. If two keys play the same pitch, it stays on until both
are released.

## Build and flash

```sh
qmk compile -kb dm9records/plaid -km trs_midi
qmk flash -kb dm9records/plaid -km trs_midi
```

To enter USBaspLoader with the USB data cable connected, hold RESET,
hold BOOT, release RESET, then release BOOT. This is separate from the
bottom-left key used to select keyboard mode.
