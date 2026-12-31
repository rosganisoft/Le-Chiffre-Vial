#pragma once

/* Double-tap RESET on the RP2040-Zero to enter the UF2 bootloader. */
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_TIMEOUT 500U

/* EC11: 20 detents with 4 pulses each is the common case. If one click
 * gives two volume steps, set this to 2 (or 1). Swap A/B in keyboard.json if it
 * turns the wrong way. */
#define ENCODER_RESOLUTION 4

/* Combos: window in ms for the keys to count as a chord. */
#define COMBO_TERM 35
