/**
 * @file fsm_func.h
 * @author timopheysky (tymopheysky@icloud.com)
 * @brief Shreder STM8S Finite state machine header
 * @version 0.1
 * @date 2023-11-05
 *
 * @copyright Copyright (c) 2023
 *
 */

#ifndef __FSM_FUNC
#define __FSM_FUNC

#include "stm8s.h"
#include "hw_driver.h"

/* Private typedef -----------------------------------------------------------*/
typedef enum {
    STNDBY_State,
    IDLE_State,
    FORWARD_State,
    REVERSE_State,
    ERROR_State
} STATES_TypeDef;

typedef enum {
    INIT_FLAG,
    PWRBTN_FLAG,
    RVSBTN_FLAG,
    PAPERLD_FLAG,
    ERROR_FLAG
} FLAGS_TypeDef;

typedef struct {
    STATES_TypeDef newState;
    void (*Transition_Clbck)(FLAGS_TypeDef *_currentFlags);
} TransitionClbck_TypeDef;

/* FSM routines prototypes----------------------------------------------------*/
void Get_Flags(FLAGS_TypeDef *_currentFlags);
static void Switch_PowerOn(FLAGS_TypeDef *_currentFlags);
static void Switch_PowerOff(FLAGS_TypeDef *_currentFlags);
static void Launch_FORWARD_State(FLAGS_TypeDef *_currentFlags); // launch timer
static void Launch_REVERSE_State(FLAGS_TypeDef *_currentFlags); // launch timer?
static void Launch_ERROR_State(FLAGS_TypeDef *_currentFlags);
static void Return_IDLE_State(FLAGS_TypeDef *_currentFlags);

#endif // !__FSM_FUNC
