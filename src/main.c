/**
 * @file main.c
 * @author timopheysky (tymopheysky@icloud.com)
 * @brief Shreder STM8S main entry point
 * @version 0.1
 * @date 2023-11-05
 *
 * @copyright Copyright (c) 2023
 *
 */

/* Includes ------------------------------------------------------------------*/
#include "hw_driver.h"

/* Private variables ---------------------------------------------------------*/
extern TransitionClbck_TypeDef const FSM_table[][5];
FLAGS_TypeDef currentFlags = INIT_FLAG;

void main(void)
{
    GPIO_Config(); /* GPIO configuration*/

#ifdef DEBUG
    /*UART configuration if DEBUG*/
    UART1_Config();
#endif // DEBUG

    STATES_TypeDef currentState = STNDBY_State;
    while (1) {
        Get_Flags(&currentFlags);
        STATES_TypeDef newState = FSM_table[currentState][currentFlags].newState;
        if (FSM_table[currentState][currentFlags].Transition_Clbck != NULL) {
            FSM_table[currentState][currentFlags].Transition_Clbck(&currentFlags);
        }
        currentState = newState;
    }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

    /* Infinite loop */
    while (1) {
    }
}

#endif // USE_FULL_ASSERT
