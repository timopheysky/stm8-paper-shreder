#include "fsm.h"
#include "hw_driver.h"
#include "systick.h"

#define FORWARD_STARTUP_MS 3000u
#define FORWARD_RUNOUT_MS  2000u

typedef void (*Action_t)(void);

typedef struct {
    FSM_State_t current;
    FSM_Event_t event;
    FSM_State_t next;
    Action_t    action;
} Transition_t;

/* --- State ---------------------------------------------------------------- */

static FSM_State_t s_state          = STATE_POWER_OFF;
static uint32_t    s_deadline       = 0;
static uint8_t     s_timer_active   = 0;
static uint32_t    s_motor_start_ms = 0;

#define OVERHEAT_CHECK_DELAY_MS 500u

/* --- Helpers -------------------------------------------------------------- */

static void start_fwd(uint16_t ms)
{
    uint32_t now     = millis();
    s_deadline       = now + ms;
    s_timer_active   = 1;
    s_motor_start_ms = now;
    motor_start_shredding();
}

/* --- Actions -------------------------------------------------------------- */

static void act_power_on(void)
{
    led_set(LED_POWER_ON, 1);
    start_fwd(FORWARD_STARTUP_MS);
}

static void act_power_off(void)
{
    led_set(LED_POWER_ON, 0);
    led_set(LED_OVERHEAT, 0);
    led_set(LED_BIN_FULL, 0);
    led_set(LED_DOOR_OPENED, 0);
    motor_stop();
    s_timer_active = 0;
}

static void act_idle(void)       { motor_stop(); }
static void act_shred(void)      { s_motor_start_ms = millis(); motor_start_shredding(); }
static void act_reverse(void)    { motor_start_reverse(); }
static void act_runout(void)     { start_fwd(FORWARD_RUNOUT_MS); }
static void act_door_open(void)  { motor_stop(); s_timer_active = 0; led_set(LED_DOOR_OPENED, 1); }
static void act_door_close(void) { led_set(LED_DOOR_OPENED, 0); }
static void act_bin_full(void)   { motor_stop(); s_timer_active = 0; led_set(LED_BIN_FULL, 1); }
static void act_bin_clear(void)  { led_set(LED_BIN_FULL, 0); }
static void act_overheat(void)   { motor_stop(); s_timer_active = 0; led_set(LED_OVERHEAT, 1); }

/* --- Transition table ----------------------------------------------------- */

#define T(cur, evt, next, act) { cur, evt, next, act }

static const Transition_t s_table[] = {
    T(STATE_POWER_OFF,     FSM_EVT_POWER_BTN,     STATE_FORWARD_TIMED, act_power_on),

    T(STATE_FORWARD_TIMED, FSM_EVT_POWER_BTN,     STATE_POWER_OFF, act_power_off),
    T(STATE_FORWARD_TIMED, FSM_EVT_TIMER_DONE,    STATE_IDLE,      act_idle),

    T(STATE_IDLE,          FSM_EVT_POWER_BTN,     STATE_POWER_OFF,  act_power_off),
    T(STATE_IDLE,          FSM_EVT_PAPER_IN,      STATE_SHREDDING,  act_shred),
    T(STATE_IDLE,          FSM_EVT_REVERSE_START, STATE_REVERSE,    act_reverse),

    T(STATE_SHREDDING,     FSM_EVT_POWER_BTN,     STATE_POWER_OFF,      act_power_off),
    T(STATE_SHREDDING,     FSM_EVT_PAPER_OUT,     STATE_FORWARD_TIMED,  act_runout),

    T(STATE_REVERSE,       FSM_EVT_POWER_BTN,     STATE_POWER_OFF, act_power_off),
    T(STATE_REVERSE,       FSM_EVT_REVERSE_STOP,  STATE_IDLE,      act_idle),

    T(STATE_FORWARD_TIMED, FSM_EVT_DOOR_OPEN,     STATE_DOOR_OPEN, act_door_open),
    T(STATE_IDLE,          FSM_EVT_DOOR_OPEN,     STATE_DOOR_OPEN, act_door_open),
    T(STATE_SHREDDING,     FSM_EVT_DOOR_OPEN,     STATE_DOOR_OPEN, act_door_open),
    T(STATE_REVERSE,       FSM_EVT_DOOR_OPEN,     STATE_DOOR_OPEN, act_door_open),

    T(STATE_DOOR_OPEN,     FSM_EVT_DOOR_CLOSED,   STATE_IDLE,      act_door_close),
    T(STATE_DOOR_OPEN,     FSM_EVT_POWER_BTN,     STATE_POWER_OFF, act_power_off),

    T(STATE_FORWARD_TIMED, FSM_EVT_BIN_FULL,      STATE_BIN_FULL,  act_bin_full),
    T(STATE_IDLE,          FSM_EVT_BIN_FULL,      STATE_BIN_FULL,  act_bin_full),
    T(STATE_SHREDDING,     FSM_EVT_BIN_FULL,      STATE_BIN_FULL,  act_bin_full),

    T(STATE_BIN_FULL,      FSM_EVT_BIN_CLEAR,     STATE_IDLE,      act_bin_clear),
    T(STATE_BIN_FULL,      FSM_EVT_POWER_BTN,     STATE_POWER_OFF, act_power_off),
    T(STATE_BIN_FULL,      FSM_EVT_DOOR_OPEN,     STATE_DOOR_OPEN, act_door_open),

    T(STATE_FORWARD_TIMED, FSM_EVT_OVERHEAT,      STATE_OVERHEAT,  act_overheat),
    T(STATE_SHREDDING,     FSM_EVT_OVERHEAT,      STATE_OVERHEAT,  act_overheat),

    T(STATE_OVERHEAT,      FSM_EVT_POWER_BTN,     STATE_POWER_OFF, act_power_off),
};

static const uint8_t TABLE_SIZE = sizeof(s_table) / sizeof(s_table[0]);

/* --- Engine --------------------------------------------------------------- */

void fsm_init(void)
{
    s_state        = STATE_POWER_OFF;
    s_timer_active = 0;
    act_power_off();
}

void fsm_process_event(FSM_Event_t evt)
{
    uint8_t i;
    for (i = 0; i < TABLE_SIZE; i++) {
        if (s_table[i].current == s_state && s_table[i].event == evt) {
            if (s_table[i].action) s_table[i].action();
            s_state = s_table[i].next;
            break;
        }
    }
}

void fsm_tick(void)
{
    if ((s_state == STATE_FORWARD_TIMED || s_state == STATE_SHREDDING)
        && (int32_t)(millis() - s_motor_start_ms) >= (int32_t)OVERHEAT_CHECK_DELAY_MS
        && is_overheat()) {
        fsm_process_event(FSM_EVT_OVERHEAT);
        return;
    }

    if (s_state != STATE_POWER_OFF && s_state != STATE_DOOR_OPEN && is_door_open()) {
        fsm_process_event(FSM_EVT_DOOR_OPEN);
        return;
    }
    if (s_state == STATE_DOOR_OPEN && !is_door_open()) {
        fsm_process_event(FSM_EVT_DOOR_CLOSED);
        return;
    }

    if (s_state != STATE_POWER_OFF && s_state != STATE_BIN_FULL && s_state != STATE_DOOR_OPEN && is_bin_full()) {
        fsm_process_event(FSM_EVT_BIN_FULL);
        return;
    }
    if (s_state == STATE_BIN_FULL && !is_bin_full()) {
        fsm_process_event(FSM_EVT_BIN_CLEAR);
        return;
    }

    if (s_timer_active && (int32_t)(millis() - s_deadline) >= 0) {
        s_timer_active = 0;
        fsm_process_event(FSM_EVT_TIMER_DONE);
        return;
    }

    if (s_state == STATE_IDLE && is_paper_loaded()) {
        fsm_process_event(FSM_EVT_PAPER_IN);
        return;
    }
    if (s_state == STATE_SHREDDING && !is_paper_loaded()) {
        fsm_process_event(FSM_EVT_PAPER_OUT);
        return;
    }
}

