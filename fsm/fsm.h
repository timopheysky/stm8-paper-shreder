#ifndef FSM_H
#define FSM_H

typedef enum {
    STATE_POWER_OFF = 0,
    STATE_FORWARD_TIMED,
    STATE_IDLE,
    STATE_SHREDDING,
    STATE_REVERSE,
    STATE_DOOR_OPEN,
    STATE_BIN_FULL,
    STATE_OVERHEAT,
} FSM_State_t;

typedef enum {
    FSM_EVT_POWER_BTN = 0,
    FSM_EVT_PAPER_IN,
    FSM_EVT_PAPER_OUT,
    FSM_EVT_REVERSE_START,
    FSM_EVT_REVERSE_STOP,
    FSM_EVT_TIMER_DONE,
    FSM_EVT_DOOR_OPEN,
    FSM_EVT_DOOR_CLOSED,
    FSM_EVT_BIN_FULL,
    FSM_EVT_BIN_CLEAR,
    FSM_EVT_OVERHEAT,
} FSM_Event_t;

void fsm_init(void);
void fsm_process_event(FSM_Event_t evt);
void fsm_tick(void);

#endif /* FSM_H */
