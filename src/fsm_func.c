/**
 * @file fsm_func.c
 * @author timopheysky (tymopheysky@icloud.com)
 * @brief Shreder STM8S Finite state machine module
 * @version 0.1
 * @date 2023-11-05
 *
 * @copyright Copyright (c) 2023
 *
 */

#include "fsm_func.h"

/*Finite state machine transition table constant*/
TransitionClbck_TypeDef const FSM_table[][5] = {
    [STNDBY_State][INIT_FLAG]     = {STNDBY_State, NULL},
    [STNDBY_State][PWRBTN_FLAG]   = {IDLE_State, Switch_PowerOn},
    [STNDBY_State][RVSBTN_FLAG]   = {STNDBY_State, NULL},
    [STNDBY_State][PAPERLD_FLAG]  = {STNDBY_State, NULL},
    [STNDBY_State][ERROR_FLAG]    = {STNDBY_State, NULL},
    [IDLE_State][INIT_FLAG]       = {IDLE_State, NULL},
    [IDLE_State][PWRBTN_FLAG]     = {STNDBY_State, Switch_PowerOff},
    [IDLE_State][RVSBTN_FLAG]     = {REVERSE_State, Launch_REVERSE_State},
    [IDLE_State][PAPERLD_FLAG]    = {FORWARD_State, Launch_FORWARD_State},
    [IDLE_State][ERROR_FLAG]      = {FORWARD_State, Launch_ERROR_State},
    [FORWARD_State][INIT_FLAG]    = {FORWARD_State, NULL},
    [FORWARD_State][PWRBTN_FLAG]  = {FORWARD_State, NULL},
    [FORWARD_State][RVSBTN_FLAG]  = {REVERSE_State, Launch_REVERSE_State},
    [FORWARD_State][PAPERLD_FLAG] = {FORWARD_State, NULL},
    [FORWARD_State][ERROR_FLAG]   = {ERROR_State, NULL},
    [REVERSE_State][INIT_FLAG]    = {REVERSE_State, NULL},
    [REVERSE_State][PWRBTN_FLAG]  = {FORWARD_State, NULL},
    [REVERSE_State][RVSBTN_FLAG]  = {REVERSE_State, Launch_REVERSE_State},
    [REVERSE_State][PAPERLD_FLAG] = {FORWARD_State, NULL},
    [REVERSE_State][ERROR_FLAG]   = {ERROR_State, NULL},
    [ERROR_State][INIT_FLAG]      = {ERROR_State, NULL},
    [ERROR_State][PWRBTN_FLAG]    = {STNDBY_State, Switch_PowerOff},
    [ERROR_State][RVSBTN_FLAG]    = {FORWARD_State, NULL},
    [ERROR_State][PAPERLD_FLAG]   = {ERROR_State, NULL},
    [ERROR_State][ERROR_FLAG]     = {ERROR_State, Launch_ERROR_State},
};

void Get_Flags(FLAGS_TypeDef *_currentFlags)
{
    ADC1_StartConversion();
    while (!ADC1_GetFlagStatus(ADC1_FLAG_EOC))
        ;

    uint8_t adcBtns            = ADC1->DRH; // reading MSB register
    volatile static butPressed = 0;
    if (adcBtns < 85 && butPressed == 0) {
        *_currentFlags = PWRBTN_FLAG;
        butPressed     = 1;
    } else if (adcBtns >= 85 && adcBtns <= 170 && butPressed == 0) {
        *_currentFlags = RVSBTN_FLAG;
        butPressed     = 1;
    } else if (adcBtns > 170 && butPressed == 1)
        butPressed = 0;
    ADC1_ClearFlag(ADC1_FLAG_EOC);
    if (!GPIO_ReadInputPin(D_SENSOR_PORT, PAPERLD_PHOTO_PIN)) {
        *_currentFlags = PAPERLD_FLAG;
    }

    if (!GPIO_ReadInputPin(HANDSENCE) || !GPIO_ReadInputPin(D_SENSOR_PORT, OPENDOOR_PIN)) {
        *_currentFlags = ERROR_FLAG;
    }
    return;

    // printf("VAR_ADC= %d", ADC2_GetConversionValue());
    // Delay(1000);
    // printf("VAR_ADC= %d", ADC2_GetConversionValue());
    /* if (!GPIO_ReadInputPin(BUTPORT, BUT1PIN) && !(*_currentFlags & PWRBTN_FLAG))
        *_currentFlags = PWRBTN_FLAG;
    if (!GPIO_ReadInputPin(BUTPORT, BUT2PIN) && !(*_currentFlags & RVSBTN_FLAG))
        *_currentFlags = RVSBTN_FLAG; */
    return;
}

static void Switch_PowerOn(FLAGS_TypeDef *_currentFlags)
{
    GPIO_WriteHigh(ACTUATOR_PORT, ONLED_PIN);
    *_currentFlags = INIT_FLAG;

#ifdef DEBUG
    printf("Switched POWER_ON\r\n");
    printf("VAR_ADC= %d\r\n", ADC1->DRH);
#endif // DEBUG
    return;
}

static void Switch_PowerOff(FLAGS_TypeDef *_currentFlags)
{
    GPIO_Write(ACTUATOR_PORT, 0x00);
    GPIO_Write(S_LEDS_PORT, 0x00);
    *_currentFlags = INIT_FLAG;

#ifdef DEBUG
    printf("Switched POWER_OFF\r\n");
#endif // DEBUG
    return;
}

static void Launch_FORWARD_State(FLAGS_TypeDef *_currentFlags)
{
    GPIO_WriteHigh(ACTUATOR_PORT, SIMISTOR_PIN);
    *_currentFlags = INIT_FLAG;

#ifdef DEBUG
    printf("Launched FORWARD\r\n");
#endif
    return;
}

static void Launch_REVERSE_State(FLAGS_TypeDef *_currentFlags)
{
    GPIO_WriteHigh(ACTUATOR_PORT, RELAY_PIN);
    GPIO_WriteHigh(ACTUATOR_PORT, SIMISTOR_PIN);
    *_currentFlags = INIT_FLAG;

#ifdef DEBUG
    printf("Launched REVERSE\r\n");
#endif
    return;
}

static void Launch_ERROR_State(FLAGS_TypeDef *_currentFlags)
{
    GPIO_WriteLow(ACTUATOR_PORT, SIMISTOR_PIN);
    GPIO_WriteLow(ACTUATOR_PORT, RELAY_PIN);
    *_currentFlags = INIT_FLAG;

#ifdef DEBUG
    printf("Launched ERROR\r\n");
#endif
    return;
}

static void Return_IDLE_State(FLAGS_TypeDef *_currentFlags)
{
    GPIO_WriteLow(ACTUATOR_PORT, SIMISTOR_PIN);
    GPIO_WriteLow(ACTUATOR_PORT, RELAY_PIN);
    *_currentFlags = INIT_FLAG;

#ifdef DEBUG
    printf("Launched INIT\r\n");
#endif
    return;
}
