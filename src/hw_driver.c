/**
 * @file hw_driver.c
 * @author timopheysky (tymopheysky@icloud.com)
 * @brief Module of hardware periphery initialisation
 * @version 0.1
 * @date 2023-11-06
 *
 * @copyright Copyright (c) 2023
 *
 */

#include "hw_driver.h"

void CLK_Config(void)
{
    CLK_DeInit();
    CLK_HSICmd(ENABLE);

    /* Clock divider to HSI/1 */
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);

    /* Output Fcpu on CLK_CCO pin */
    CLK_SYSCLKConfig(CLK_PRESCALER_CPUDIV1);
}

void GPIO_Config(void)
{
    /* Initialize D_Sensors inputs*/
    GPIO_Init(D_SENSOR_PORT, OPENDOOR_PIN | PAPERLD_PHOTO_PIN, GPIO_MODE_IN_FL_NO_IT);
    GPIO_Init(HANDSENCE, GPIO_MODE_IN_FL_NO_IT);

    /* Initialize S_LEDs outputs*/
    GPIO_Init(S_LEDS_PORT, SFYLED_PIN | OVRLED_PIN | HOTLED_PIN | JAMLED_PIN | TCHLED_PIN, GPIO_MODE_OUT_PP_LOW_FAST);

    /* Initialize Actuators outputs*/
    GPIO_Init(ACTUATOR_PORT, RELAY_PIN | SIMISTOR_PIN | ONLED_PIN, GPIO_MODE_OUT_PP_LOW_FAST);

    /*  Init GPIO for A_sensor */
    //GPIO_Init(A_SENSOR_PORT, CURRENT_PIN | BUTTONS_PIN | OVRFLOW_PIN, GPIO_MODE_IN_FL_NO_IT);
    return;
}

uint8_t ADC_Read(uint8_t ADC_Channel)
{
    /* Init ADC2 peripheral */
    ADC1_Init(ADC1_CONVERSIONMODE_SINGLE, ADC_Channel, ADC1_PRESSEL_FCPU_D2, 
        ADC1_EXTTRIG_TIM, DISABLE, ADC1_ALIGN_LEFT, ADC1_SCHMITTTRIG_ALL, DISABLE);

    /*Start Conversion !!*/
    ADC1_StartConversion();
    while(!ADC1_GetFlagStatus(ADC1_FLAG_EOC))
        ;
    ADC1_DeInit();
    return ADC1->DRH;
}

#ifdef DEBUG
void UART1_Config(void)
{
    UART1_DeInit();
    /* UART1 configuration ------------------------------------------------------*/
    /* UART1 configured as follow:
          - BaudRate = 115200 baud
          - Word Length = 8 Bits
          - One Stop Bit
          - No parity
          - Receive and transmit enabled
          - UART1 Clock disabled
    */
    UART1_Init((uint32_t)115200, UART1_WORDLENGTH_8D,
               UART1_STOPBITS_1, UART1_PARITY_NO,
               UART1_SYNCMODE_CLOCK_DISABLE, UART1_MODE_TX_ENABLE);
}

/**
 * @brief Retargets the C library functions to the UART3.
 * @param c Character to send/recive
 * @retval char Character sent/recive
 */
PUTCHAR_PROTOTYPE
{
    // Write a character to the UART3
    UART1_SendData8(c);
    // Loop until the end of transmission
    while (UART1_GetFlagStatus(UART1_FLAG_TXE) == RESET)
        ;
    return (c);
}

GETCHAR_PROTOTYPE
{
#ifdef _COSMIC_
    char c = 0;
#else
    int c = 0;
#endif
    /* Loop until the Read data register flag is SET */
    while (UART1_GetFlagStatus(UART1_FLAG_RXNE) == RESET)
        ;
    c = UART1_ReceiveData8();
    return (c);
}
#endif // DEBUG
