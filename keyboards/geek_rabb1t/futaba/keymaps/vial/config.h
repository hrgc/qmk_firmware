/* SPDX-License-Identifier: GPL-2.0-or-later */

#pragma once

#define VIAL_KEYBOARD_UID {0xAC, 0x5B, 0x15, 0xC5, 0xB2, 0x0E, 0x96, 0xB0}

#define VIAL_UNLOCK_COMBO_ROWS { 0, 4 }
#define VIAL_UNLOCK_COMBO_COLS { 0, 0 }

#define DYNAMIC_KEYMAP_LAYER_COUNT 8

// 左右のShift(EscとEnterの長押し)を同時に押すと Caps Word(1単語だけ大文字)になる
#define BOTH_SHIFTS_TURNS_ON_CAPS_WORD
