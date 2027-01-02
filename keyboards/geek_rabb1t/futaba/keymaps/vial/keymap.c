// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include <print.h>
#include "qmk_settings.h"
#include "via.h"
#include "../trackpad/gr_trackpad65_config.h"

// 並び順は vial.json の customKeycodes と一致させること(先頭32個はトラックパッド用)。
enum futaba_keycodes {
    JIS_TOGG = GRTL_4T + 1, // PC側の配列設定に合わせて US / JIS を切り替える
    XL_TOGG,                // Excelレイヤーの入/切
    XL_EDIT,                // a: セルの末尾から編集
    XL_INS,                 // i: セルの先頭から編集
    XL_DD,                  // dd: 行を削除
    XL_GOTO,                // g: 先頭へ / Shift+g: 末尾へ
    XL_OPEN,                // o: 下に行を挿入 / Shift+o: 上に行を挿入
    PR_PAREN,               // () を入力して中へ
    PR_CURLY,               // {} を入力して中へ
    PR_BRACK,               // [] を入力して中へ
    PR_DQUOT,               // "" を入力して中へ
    XL_VIS,                 // v: 選択モードの入/切 / Shift+v: 行を選択して選択モード
    SY_LE,                  // <= を入力
    SY_GE                   // >= を入力
};

#define EXCEL_LAYER 6
#define EXCEL_BIT ((layer_state_t)1 << EXCEL_LAYER)
#define HOLD_LAYER_BITS ((layer_state_t)0x3E) // レイヤー1〜5

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // 基本
    [0] = LAYOUT(
        LT(2, KC_TAB),  KC_Q,    KC_W,    KC_E,           KC_R,          KC_T,    JIS_TOGG, XL_TOGG, KC_PSCR, KC_Y,           KC_U,          KC_I,            KC_O,    KC_P,    KC_MINS,
        MO(1),          KC_A,    KC_S,    KC_D,           KC_F,          KC_G,                                KC_H,           KC_J,          KC_K,            KC_L,    KC_SCLN, S(KC_MINS),
        LT(4, KC_LNG2), KC_Z,    KC_X,    KC_C,           KC_V,          KC_B,                                KC_N,           KC_M,          KC_COMM,         KC_DOT,  KC_SLSH, RALT_T(KC_LNG1),
                        KC_LGUI, KC_LALT, LCTL_T(KC_DEL), LT(3, KC_SPC), LSFT_T(KC_ESC),    LOW_SPEED,        RSFT_T(KC_ENT), LT(5, KC_SPC), RCTL_T(KC_BSPC), KC_RALT, KC_RGUI,

        MS_BTN1, KC_NO, KC_NO, KC_NO, KC_NO,
        MS_BTN2, KC_NO, KC_NO, KC_NO, KC_NO,
        MS_BTN3, G(C(KC_LEFT)), MS_BTN5, G(C(KC_RGHT)), MS_BTN4,
        G(KC_S), G(C(KC_LEFT)), G(C(KC_RGHT)), G(C(KC_RGHT)), G(C(KC_LEFT)),
        GRTL_CS, GRTL_SS, GRTL_CC, GRTL_CA, GRTL_RVS, GRTL_RHS, GRTL_IC, GRTL_IS, GRTL_SO,
        GRT_VAL_5, GRT_VAL_4, GRT_VAL_2, GRT_OFF, GRT_ON, GRT_OFF, GRT_ON, GRT_ON, GRT_OFF,
        GRTL_1T, GRTL_2T, GRTL_3T, GRTL_4T
    ),

    // 記号1: このレイヤーだけで全部の記号が打てる
    [1] = LAYOUT(
        _______, KC_NO,   KC_DLR,   KC_HASH,  KC_AMPR,  KC_CIRC,  _______, _______, _______, KC_EXLM, KC_LPRN, KC_ASTR, KC_RPRN, KC_QUOT, _______,
        _______, KC_NO,   KC_AT,    KC_BSLS,  KC_PIPE,  KC_PERC,                             KC_LEFT, KC_LCBR, KC_EQL,  KC_RCBR, KC_DQUO, _______,
        _______, KC_NO,   PR_DQUOT, PR_BRACK, PR_CURLY, PR_PAREN,                            KC_TILD, KC_LBRC, KC_PLUS, KC_RBRC, KC_GRV,  _______,
                 _______, _______,  _______,  _______,  _______,           _______,          _______, _______, _______, _______, _______,

        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______
    ),

    // 記号2
    [2] = LAYOUT(
        _______, KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   _______, _______, _______, KC_CIRC, KC_AMPR, KC_HASH, KC_DLR,  KC_PERC, _______,
        _______, KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,                              KC_LEFT, KC_PIPE, KC_EQL,  KC_BSLS, KC_AT,   _______,
        _______, KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,                              KC_NO,   KC_NO,   SY_LE,   SY_GE,   KC_NO,   _______,
                 _______, _______, _______, _______, _______,          _______,          _______, _______, _______, _______, _______,

        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______
    ),

    // 数字と演算子
    [3] = LAYOUT(
        _______, KC_PERC, KC_LPRN, KC_RPRN, KC_CIRC, KC_NO,   _______, _______, _______, KC_COLN, KC_7,    KC_8,    KC_9,    KC_COMM, _______,
        _______, KC_SLSH, KC_PMNS, KC_ASTR, KC_PLUS, KC_EQL,                             KC_NO,   KC_4,    KC_5,    KC_6,    KC_0,    _______,
        _______, KC_LABK, KC_RABK, KC_NO,   KC_NO,   KC_NO,                              KC_NO,   KC_1,    KC_2,    KC_3,    KC_DOT,  _______,
                 _______, _______, _______, _______, _______,          _______,          _______, _______, _______, _______, _______,

        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______
    ),

    // ファンクション、マクロ、音量
    [4] = LAYOUT(
        _______, XL_TOGG, KC_NO,   KC_NO,   KC_NO,   KC_NO,   _______, _______, _______, KC_NO,   KC_F7,   KC_F8,   KC_F9,   KC_F12,  _______,
        _______, KC_NO,   KC_MUTE, KC_VOLD, KC_VOLU, KC_NO,                              KC_NO,   KC_F4,   KC_F5,   KC_F6,   KC_F10,  _______,
        _______, DM_REC1, DM_PLY1, DM_REC2, DM_PLY2, DM_RSTP,                            KC_NO,   KC_F1,   KC_F2,   KC_F3,   KC_F11,  _______,
                 _______, _______, _______, _______, _______,          _______,          _______, _______, _______, _______, _______,

        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______
    ),

    // 移動と編集、ウィンドウ操作
    [5] = LAYOUT(
        _______, C(KC_A), C(KC_LEFT), KC_UP,   C(KC_RGHT), KC_PGUP, _______, _______, _______, KC_NO,         G(KC_LEFT), G(KC_RGHT), KC_NO,         KC_NO,   _______,
        _______, KC_HOME, KC_LEFT,    KC_DOWN, KC_RGHT,    KC_END,                             G(C(KC_LEFT)), G(KC_DOWN), G(KC_UP),   G(C(KC_RGHT)), KC_NO,   _______,
        _______, C(KC_Z), C(KC_X),    C(KC_C), C(KC_V),    KC_PGDN,                            C(A(KC_TAB)),  KC_NO,      KC_NO,      KC_NO,         KC_NO,   _______,
                 _______, _______,    _______, _______,    _______,          _______,          _______,       _______,    _______,    _______,       _______,

        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______
    ),

    // Excel(vim風)。親指のShiftか、vの選択モードで範囲選択になる
    [6] = LAYOUT(
        _______, TO(0),   C(KC_RGHT), KC_PGUP,   C(KC_PGUP), C(KC_PGDN), _______, _______, _______, C(KC_C),  C(KC_Z), XL_INS,  XL_OPEN, C(KC_V),    _______,
        _______, XL_EDIT, C(KC_S),    XL_DD,     KC_PGDN,    XL_GOTO,                               KC_LEFT,  KC_DOWN, KC_UP,   KC_RGHT, C(KC_SCLN), _______,
        _______, C(KC_Y), KC_DEL,     C(KC_SPC), XL_VIS,     C(KC_LEFT),                            S(KC_F4), C(KC_X), KC_HOME, KC_F4,   C(KC_F),    _______,
                 _______, _______,    _______,   _______,    _______,             _______,          _______,  _______, _______, _______, _______,

        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______
    ),

    [7] = LAYOUT(
        KC_NO,   KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    TO(0),   _______, _______, _______, _______, _______, _______, _______, _______,
        KC_NO,   KC_4,    KC_2,    KC_D,    KC_F,    KC_G,                               _______, _______, _______, _______, _______, _______,
        KC_NO,   KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                               _______, _______, _______, _______, _______, _______,
                 KC_LBRC, KC_RBRC, KC_LCTL, KC_SPC,  LSFT_T(KC_ESC),   _______,          _______, _______, _______, _______, _______,

        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______
    )
};

const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][2] = {
    [0] = { ENCODER_CCW_CW(KC_PGDN, KC_PGUP) },
    [1] = { ENCODER_CCW_CW(_______, _______) },
    [2] = { ENCODER_CCW_CW(_______, _______) },
    [3] = { ENCODER_CCW_CW(_______, _______) },
    [4] = { ENCODER_CCW_CW(_______, _______) },
    [5] = { ENCODER_CCW_CW(_______, _______) },
    [6] = { ENCODER_CCW_CW(_______, _______) },
    [7] = { ENCODER_CCW_CW(_______, _______) }
};

/* ---------------------------------------------------------------------------
 * US / JIS 切り替え
 *
 * キーマップは常にUS配列で書く。JISモード中は、PCがJIS配列として解釈したときに
 * 同じ文字になるキーへ、送信の直前に置き換える。
 * ------------------------------------------------------------------------- */

// process_key_override.c と同じく、宣言がヘッダーにないため自前で宣言する。
extern void set_weak_override_mods(uint8_t mods);
extern void clear_weak_override_mods(void);
extern void set_suppressed_override_mods(uint8_t mods);
extern void clear_suppressed_override_mods(void);

static bool jis_mode = false;

// USのキー(+Shift)と同じ文字になる、JISのキー。変換が不要ならそのまま返す。
static uint16_t us_to_jis(uint8_t code, bool shift) {
    if (shift) {
        switch (code) {
            case KC_GRV:  return S(KC_EQL);  // ~
            case KC_2:    return KC_LBRC;    // @
            case KC_6:    return KC_EQL;     // ^
            case KC_7:    return S(KC_6);    // &
            case KC_8:    return S(KC_QUOT); // *
            case KC_9:    return S(KC_8);    // (
            case KC_0:    return S(KC_9);    // )
            case KC_MINS: return S(KC_INT1); // _
            case KC_EQL:  return S(KC_SCLN); // +
            case KC_LBRC: return S(KC_RBRC); // {
            case KC_RBRC: return S(KC_NUHS); // }
            case KC_BSLS: return S(KC_INT3); // |
            case KC_SCLN: return KC_QUOT;    // :
            case KC_QUOT: return S(KC_2);    // "
        }
        return S(code);
    }
    switch (code) {
        case KC_GRV:  return S(KC_LBRC); // `
        case KC_EQL:  return S(KC_MINS); // =
        case KC_LBRC: return KC_RBRC;    // [
        case KC_RBRC: return KC_NUHS;    // ]
        case KC_BSLS: return KC_INT1;    // バックスラッシュ
        case KC_QUOT: return S(KC_7);    // '
    }
    return code;
}

typedef struct {
    keypos_t pos;
    uint8_t  code; // 0なら空き
} jis_held_t;

static jis_held_t jis_held[8];
static uint8_t    jis_override_code = 0; // Shiftの状態を上書きしている送信中のキー

static void jis_clear_override(void) {
    if (jis_override_code) {
        clear_weak_override_mods();
        clear_suppressed_override_mods();
        jis_override_code = 0;
    }
}

static uint8_t mods_to_bits(uint8_t mods) {
    return (mods & 0x10) ? (mods & 0x0F) << 4 : (mods & 0x0F);
}

// 実際に押されているShiftに関係なく、指定した修飾キーで送る。離す処理は process_jis が行う。
static void press_with_mods(uint8_t code, uint8_t mods, keyrecord_t *record) {
    jis_clear_override();
    clear_weak_mods();
    set_suppressed_override_mods(MOD_MASK_SHIFT);
    set_weak_override_mods(mods);
    jis_override_code = code;
    send_keyboard_report(); // 先にShiftの状態を確定させてから、キーを送る
    register_code(code);

    for (uint8_t i = 0; i < ARRAY_SIZE(jis_held); i++) {
        if (!jis_held[i].code) {
            jis_held[i].pos  = record->event.key;
            jis_held[i].code = code;
            return;
        }
    }
    // 記録する空きがないときは、押しっぱなしにならないようにすぐ離す。
    unregister_code(code);
    jis_clear_override();
    send_keyboard_report();
}

// 戻り値がfalseなら、変換して送信済み。
static bool process_jis(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        // モードやレイヤーが途中で変わっても、押したときに送ったキーを離す。
        for (uint8_t i = 0; i < ARRAY_SIZE(jis_held); i++) {
            if (jis_held[i].code && KEYEQ(jis_held[i].pos, record->event.key)) {
                uint8_t code     = jis_held[i].code;
                jis_held[i].code = 0;
                unregister_code(code);
                if (jis_override_code == code) {
                    jis_clear_override();
                    send_keyboard_report();
                }
                return false;
            }
        }
        return true;
    }

    // 次のキーが押されたら、前のキーのためのShift上書きは終わり。
    jis_clear_override();
    if (!jis_mode) return true;

    if (IS_QK_MOD_TAP(keycode)) {
        if (record->tap.count == 0) return true;
        keycode = QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
    } else if (IS_QK_LAYER_TAP(keycode)) {
        if (record->tap.count == 0) return true;
        keycode = QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);
    }
    if (keycode > QK_MODS_MAX) return true;

    uint8_t code     = QK_MODS_GET_BASIC_KEYCODE(keycode);
    uint8_t key_mods = mods_to_bits(QK_MODS_GET_MODS(keycode));
    bool    shift    = (get_mods() | key_mods) & MOD_MASK_SHIFT;

    // Caps Word 中の「-」は「_」になる。
    bool caps_underscore = is_caps_word_on() && code == KC_MINS && !((get_mods() | key_mods) & ~MOD_MASK_SHIFT);
    if (caps_underscore) shift = true;

    uint16_t target = us_to_jis(code, shift);
    if (target == (shift ? S(code) : code)) return true;

    if (is_caps_word_on() && !caps_underscore) caps_word_off();

    press_with_mods(QK_MODS_GET_BASIC_KEYCODE(target), (key_mods & ~MOD_MASK_SHIFT) | ((target & QK_LSFT) ? MOD_BIT(KC_LSFT) : 0), record);
    return false;
}

static void toggle_jis_mode(void) {
    jis_mode = !jis_mode;
    eeconfig_update_user(jis_mode);
}

// USの文字を、現在のモードに合わせて1回打つ。
static void tap_us(uint16_t keycode) {
    if (jis_mode) {
        keycode = us_to_jis(QK_MODS_GET_BASIC_KEYCODE(keycode), keycode & QK_LSFT);
    }
    tap_code16(keycode);
}

// 押している修飾キーの影響を受けずに、2文字を続けて打つ。
static void tap_two(uint16_t first, uint16_t second, bool move_inside) {
    uint8_t mods = get_mods();
    clear_mods();
    clear_weak_mods();
    tap_us(first);
    tap_us(second);
    if (move_inside) tap_code(KC_LEFT);
    set_mods(mods);
    send_keyboard_report();
}

/* ---------------------------------------------------------------------------
 * Excelレイヤー
 * ------------------------------------------------------------------------- */

static bool excel_suspended = false;
static bool excel_visual    = false; // vの選択モード中
static bool excel_editing   = false; // i / a で編集に入ったあと

// レイヤー6は1〜5より優先されるので、1〜5を押している間だけ6を外す。
// これで、Excelレイヤー中も親指の長押しで数字などを入力できる。
layer_state_t layer_state_set_user(layer_state_t state) {
    if (state & HOLD_LAYER_BITS) {
        if (state & EXCEL_BIT) {
            excel_suspended = true;
            state &= ~EXCEL_BIT;
        }
    } else if (excel_suspended) {
        excel_suspended = false;
        state |= EXCEL_BIT;
    }
    return state;
}

static void excel_off(void) {
    excel_suspended = false;
    excel_visual    = false;
    layer_move(0);
}

static void excel_toggle(void) {
    if (excel_suspended || IS_LAYER_ON(EXCEL_LAYER)) {
        excel_off();
    } else {
        if (excel_editing) tap_code(KC_ENT); // 編集を確定して戻る
        excel_editing = false;
        excel_visual  = false;
        layer_move(EXCEL_LAYER);
        tap_code(KC_LNG2); // 日本語入力のままだと操作キーがIMEに取られる
    }
}

static void excel_edit(bool from_start) {
    tap_code(KC_F2);
    if (from_start) tap_code(KC_HOME);
    excel_off();
    excel_editing = true;
}

// 行の挿入・削除には、USでもJISでも同じテンキーの + - を使う。
static void excel_delete_row(void) {
    tap_code16(S(KC_SPC));
    tap_code16(C(KC_PMNS));
}

static void excel_insert_row(bool above) {
    tap_code(KC_ESC); // コピー中だと、空行ではなくコピーした内容が挿入されるため
    if (!above) tap_code(KC_DOWN);
    tap_code16(S(KC_SPC));
    tap_code16(C(KC_PPLS));
}

// 選択モードの移動と、選択モード・編集中の解除。戻り値がfalseなら送信済み。
static bool track_excel(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed || (!excel_visual && !excel_editing)) return true;

    if (IS_QK_MOD_TAP(keycode)) {
        if (record->tap.count == 0) return true;
        keycode = QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
    } else if (IS_QK_LAYER_TAP(keycode)) {
        if (record->tap.count == 0) return true;
        keycode = QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);
    }

    uint8_t code = keycode <= QK_MODS_MAX ? QK_MODS_GET_BASIC_KEYCODE(keycode) : KC_NO;
    uint8_t mods = keycode <= QK_MODS_MAX ? mods_to_bits(QK_MODS_GET_MODS(keycode)) : 0;

    // 別のセルやアプリに移った可能性があるときは、あとで Enter を送らない。
    // Alt は Alt+Enter(セル内改行)で使うので、ここでは解除しない。
    if (IS_MOUSE_KEYCODE(code) || code == KC_TAB || code == KC_ESC || code == KC_LGUI || code == KC_RGUI || ((mods | get_mods()) & MOD_MASK_GUI)) {
        excel_editing = false;
    }

    if (!excel_visual) return true;

    switch (keycode) {
        case KC_LEFT:
        case KC_DOWN:
        case KC_UP:
        case KC_RGHT:
        case KC_HOME:
        case KC_PGUP:
        case KC_PGDN:
        case C(KC_LEFT):
        case C(KC_RGHT):
            if (!IS_LAYER_ON(EXCEL_LAYER)) break;
            press_with_mods(code, mods | MOD_BIT(KC_LSFT), record);
            return false;
        // 選択を続けるキー
        case XL_VIS:
        case XL_DD: // 解除は2回目のdで行う
        case XL_GOTO:
        case C(KC_SPC):
        case JIS_TOGG:
        case HIGH_SPEED:
        case LOW_SPEED:
        case SCROLL_MODE:
        case KC_LCTL ... KC_RGUI:
        case QK_MOMENTARY ... QK_MOMENTARY_MAX:
            return true;
    }
    excel_visual = false;
    return true;
}

static bool process_excel(uint16_t keycode, bool pressed) {
    static bool     d_pending = false;
    static uint16_t d_timer   = 0;

    if (!pressed) return true;

    bool second_d = d_pending && timer_elapsed(d_timer) < 500;
    d_pending     = false;

    uint8_t mods  = get_mods();
    bool    shift = mods & MOD_MASK_SHIFT;

    switch (keycode) {
        case XL_TOGG:
            excel_toggle();
            return false;
        case XL_DD:
            if (!second_d) {
                d_pending = true;
                d_timer   = timer_read();
                return false;
            }
            break;
        case XL_EDIT:
        case XL_INS:
        case XL_GOTO:
        case XL_OPEN:
        case XL_VIS:
            break;
        default:
            return true;
    }

    clear_mods();
    clear_weak_mods();
    switch (keycode) {
        case XL_DD:   excel_visual = false; excel_delete_row(); break;
        case XL_EDIT: excel_edit(false); break;
        case XL_INS:  excel_edit(true); break;
        case XL_GOTO:
            if (excel_visual) {
                tap_code16(shift ? C(S(KC_END)) : C(S(KC_HOME)));
            } else {
                tap_code16(shift ? C(KC_END) : C(KC_HOME));
            }
            break;
        case XL_VIS:
            excel_visual = shift || !excel_visual;
            if (shift) tap_code16(S(KC_SPC));
            break;
        case XL_OPEN: excel_insert_row(shift); break;
    }
    set_mods(mods);
    send_keyboard_report();
    return false;
}

/* ------------------------------------------------------------------------- */

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!track_excel(keycode, record)) return false;
    if (!process_jis(keycode, record)) return false;
    if (!process_excel(keycode, record->event.pressed)) return false;

    if (keycode >= JIS_TOGG && keycode <= SY_GE) {
        if (record->event.pressed) {
            switch (keycode) {
                case JIS_TOGG: toggle_jis_mode(); break;
                case PR_PAREN: tap_two(KC_LPRN, KC_RPRN, true); break;
                case PR_CURLY: tap_two(KC_LCBR, KC_RCBR, true); break;
                case PR_BRACK: tap_two(KC_LBRC, KC_RBRC, true); break;
                case PR_DQUOT: tap_two(KC_DQUO, KC_DQUO, true); break;
                case SY_LE:    tap_two(KC_LABK, KC_EQL, false); break;
                case SY_GE:    tap_two(KC_RABK, KC_EQL, false); break;
            }
        }
        return false;
    }
    return true;
}

/* ---------------------------------------------------------------------------
 * 起動時の設定
 * ------------------------------------------------------------------------- */

// 次の兼用キーだけは、別のキーを押した時点で長押しにする(Hold On Other Key Press)。
// SpaceやBackSpaceなど、単押しの直後に文字を打つキーは誤爆しやすいので、Vialの設定に従う。
bool qs_hold_on_other_key_press_user(uint16_t keycode, bool setting) {
    switch (keycode) {
        case LCTL_T(KC_DEL):
        case LT(2, KC_TAB):
            return true;
    }
    // Shiftの兼用キー(Esc、Enter)
    if (IS_QK_MOD_TAP(keycode) && (QK_MOD_TAP_GET_MODS(keycode) & 0x0F) == MOD_LSFT) return true;
    return setting;
}

static bool settings_were_reset = false;

// 新しいファームウェアの初回起動では、この直後にVialの設定が初期化される。
void via_init_kb(void) {
    settings_were_reset = !via_eeprom_is_valid();
}

// futaba.c は keyboard_post_init_user を呼ばないので、最初のスキャンで読み込む。
void matrix_scan_user(void) {
    static bool initialized = false;
    if (initialized) return;
    initialized = true;

    jis_mode = eeconfig_read_user() & 1;

    if (settings_were_reset) {
        // 誤爆対策。兼用キーを押したまま別のキーを「押した」だけでは長押しにせず、
        // 別のキーを「押して離した」ときか、200ms経過したときに長押しと判定する。
        // Vialアプリの QMK Settings > Tap-Hold でいつでも変更できる(ID 8)。
        uint8_t tapping = 1 /* Permissive hold */ | 2 /* Ignore mod tap interrupt */;
        qmk_settings_set(8, &tapping, sizeof(tapping));
    }
}
