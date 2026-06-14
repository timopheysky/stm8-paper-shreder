#ifndef FSM_TYPES_H
#define FSM_TYPES_H

#include "stm8s.h"

typedef enum {
    STATE_POWER_OFF = 0,
    STATE_FORWARD_TIMED,
    STATE_IDLE,
    STATE_SHREDDING,
    STATE_REVERSE,
    STATE_COUNT
} FSM_State_t;

typedef enum {
    FSM_BTN_NONE = 0,
    FSM_BTN_REVERSE,
    FSM_BTN_POWER
} FSM_ButtonId_t;

typedef enum {
    FSM_LED_POWER = 0
} FSM_LedId_t;

typedef struct {
    FSM_ButtonId_t (*read_button)(void);
    uint8_t        (*is_paper_loaded)(void);
    void           (*motor_fwd)(void);
    void           (*motor_rev)(void);
    void           (*motor_stop)(void);
    void           (*set_led)(FSM_LedId_t id, uint8_t on);
    uint32_t       (*get_ms)(void);
} FSM_HwIface_t;

typedef uint8_t (*FSM_Condition_t)(void);
typedef void    (*FSM_Action_t)(void);

typedef struct {
    FSM_State_t     current;
    FSM_Condition_t condition;
    FSM_State_t     next;
    FSM_Action_t    action;
} FSM_StateTransition_t;

#endif /* FSM_TYPES_H */
