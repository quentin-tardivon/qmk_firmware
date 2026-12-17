/* F-16 ICP + MFD keymap for the OLKB Planck (DCS F-16C / Falcon BMS)
 *
 * The board shows up as a keyboard AND an 80-button game controller.
 * Everything on the main layer sends controller buttons, never keystrokes,
 * so nothing collides with keyboard shortcuts in either sim.
 *
 * Button numbers in comments are 1-based, as DCS/BMS display them.
 *   1-32   ICP (31/32 = INC/DEC rocker)
 *   41-60  Left MFD  OSB n = button 40 + n
 *   61-80  Right MFD OSB n = button 60 + n
 *
 * Needs JOYSTICK_BUTTON_COUNT > 32: see qmk_joystick_80_buttons.patch.
 */
#include QMK_KEYBOARD_H

enum layers { _MAIN, _FN };

/* ---- ICP: QMK JS_n is 0-based, so JS_0 = button 1 ------------------------ */
#define ICP_1     JS_0   // 1  T-ILS
#define ICP_2     JS_1   // 2  ALOW
#define ICP_3     JS_2   // 3
#define ICP_4     JS_3   // 4  STPT
#define ICP_5     JS_4   // 5  CRUS
#define ICP_6     JS_5   // 6  TIME
#define ICP_7     JS_6   // 7  MARK
#define ICP_8     JS_7   // 8  FIX
#define ICP_9     JS_8   // 9  A-CAL
#define ICP_0     JS_9   // 10 M-SEL
#define ICP_RCL   JS_10  // 11
#define ICP_ENTR  JS_11  // 12
#define ICP_COM1  JS_12  // 13
#define ICP_COM2  JS_13  // 14
#define ICP_IFF   JS_14  // 15
#define ICP_LIST  JS_15  // 16
#define ICP_AA    JS_16  // 17 A-A master mode
#define ICP_AG    JS_17  // 18 A-G master mode
#define DCS_UP    JS_18  // 19 Data Control Switch up
#define DCS_DN    JS_19  // 20 down
#define DCS_RTN   JS_20  // 21 RTN (left)
#define DCS_SEQ   JS_21  // 22 SEQ (right)
#define BTN_DRIFT 22     // 23 DRIFT C/O switch -> DRIFT C/O  (0-based index)
#define BTN_NORM  23     // 24                  -> NORM
#define DRF_WRN   JS_24  // 25                  -> WARN RESET
#define FLIR_UP   JS_25  // 26 FLIR wobbler up
#define FLIR_DN   JS_26  // 27 FLIR wobbler down
#define FLIR_GN   JS_27  // 28 FLIR GAIN
#define FLIR_LV   JS_28  // 29 FLIR LVL
#define FLIR_AGC  JS_29  // 30 FLIR AGC
#define ICP_DEC   JS_30  // 31 INC/DEC rocker: DEC (down)
#define ICP_INC   JS_31  // 32 INC/DEC rocker: INC (up)

#define LMFD_BASE 40     // 0-based index of LMFD OSB 1 is 40 -> button 41
#define RMFD_BASE 60     // RMFD OSB 1 -> button 61

enum custom_keycodes {
    OSB_1 = SAFE_RANGE, OSB_2, OSB_3, OSB_4, OSB_5, OSB_6, OSB_7, OSB_8, OSB_9, OSB_10,
    OSB_11, OSB_12, OSB_13, OSB_14, OSB_15, OSB_16, OSB_17, OSB_18, OSB_19, OSB_20,
    MFD_SW,     // toggle which MFD the OSB block drives
    DRIFT_TG,   // DRIFT C/O <-> NORM
    DRIFT_NRM,  // force NORM (resync)
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* MAIN
 * ,-----------------------------------------------------------------------------------.
 * | COM1 | COM2 | IFF  | LIST | A-A  | A-G  |MFD LR|OSB 1 |OSB 2 |OSB 3 |OSB 4 |OSB 5 |  top edge
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |  1   |  2   |  3   | RCL  |WRNRST|DCS ^ |DRIFT |OSB 20|OSB 19|OSB 18|OSB 17|OSB 16|  left edge, top->bottom
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |  4   |  5   |  6   | ENTR |DCS < |DCS v |DCS > |OSB 6 |OSB 7 |OSB 8 |OSB 9 |OSB 10|  right edge, top->bottom
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |  7   |  8   |  9   |  0   | DEC v| INC ^|  FN  |OSB 15|OSB 14|OSB 13|OSB 12|OSB 11|  bottom edge
 * `-----------------------------------------------------------------------------------'
 */
[_MAIN] = LAYOUT_planck_grid(
    ICP_COM1, ICP_COM2, ICP_IFF, ICP_LIST, ICP_AA,  ICP_AG,  MFD_SW,   OSB_1,  OSB_2,  OSB_3,  OSB_4,  OSB_5,
    ICP_1,    ICP_2,    ICP_3,   ICP_RCL,  DRF_WRN, DCS_UP,  DRIFT_TG, OSB_20, OSB_19, OSB_18, OSB_17, OSB_16,
    ICP_4,    ICP_5,    ICP_6,   ICP_ENTR, DCS_RTN, DCS_DN,  DCS_SEQ,  OSB_6,  OSB_7,  OSB_8,  OSB_9,  OSB_10,
    ICP_7,    ICP_8,    ICP_9,   ICP_0,    ICP_DEC, ICP_INC, MO(_FN),  OSB_15, OSB_14, OSB_13, OSB_12, OSB_11
),

/* FN (hold)
 * ,-----------------------------------------------------------------------------------.
 * | Esc  |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |  F7  |  F8  |  F9  | F10  | F11  |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      | NORM |      |      |      |      | F12  |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      | GAIN | LVL  | AGC  |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Boot |      |      |      |FLIR v|FLIR ^| (FN) |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_FN] = LAYOUT_planck_grid(
    KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,     KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
    _______, _______, _______, _______, _______, _______, DRIFT_NRM, _______, _______, _______, _______, KC_F12,
    _______, _______, _______, _______, FLIR_GN, FLIR_LV, FLIR_AGC,  _______, _______, _______, _______, _______,
    QK_BOOT, _______, _______, _______, FLIR_DN, FLIR_UP, _______,   _______, _______, _______, _______, _______
)

};

static bool    mfd_right = false;   // false = left MFD
static bool    drift_co  = false;   // sims start with the switch in NORM
static uint8_t osb_held[20];        // button actually pressed for each OSB key (so release always matches)
static uint8_t drift_held;

#ifdef AUDIO_ENABLE
float mfd_left_song[][2]  = SONG(E__NOTE(_C5));
float mfd_right_song[][2] = SONG(E__NOTE(_G5), E__NOTE(_G5));
#endif

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    bool pressed = record->event.pressed;

    if (keycode >= OSB_1 && keycode <= OSB_20) {
        uint8_t i = keycode - OSB_1;
        if (pressed) {
            osb_held[i] = (mfd_right ? RMFD_BASE : LMFD_BASE) + i;
            register_joystick_button(osb_held[i]);
        } else {
            unregister_joystick_button(osb_held[i]);
        }
        return false;
    }

    switch (keycode) {
        case MFD_SW:
            if (pressed) {
                mfd_right = !mfd_right;
#ifdef AUDIO_ENABLE
                if (mfd_right) PLAY_SONG(mfd_right_song); else PLAY_SONG(mfd_left_song);
#endif
            }
            return false;

        case DRIFT_TG:
        case DRIFT_NRM:
            if (pressed) {
                drift_co   = (keycode == DRIFT_TG) ? !drift_co : false;
                drift_held = drift_co ? BTN_DRIFT : BTN_NORM;
                register_joystick_button(drift_held);
            } else {
                unregister_joystick_button(drift_held);
            }
            return false;
    }
    return true;
}
