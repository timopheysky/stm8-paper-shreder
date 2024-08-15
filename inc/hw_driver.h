/**
 * @file hw_driver.h
 * @author timopheysky (tymopheysky@icloud.com)
 * @brief
 * @version 0.1
 * @date 2023-11-05
 *
 * @copyright Copyright (c) 2023
 *
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HW_DRIVER_H
#define __HW_DRIVER_H

/* Includes ------------------------------------------------------------------*/
#include "stm8s.h"
#include "stdlib.h"
#include "fsm_func.h"

/* Private define ------------------------------------------------------------*/
#define DEBUG 1

/* Analog Inputs configuration */
#define CURRENT_ADC_CH ADC1_CHANNEL_4
#define BUTTONS_ADC_CH ADC1_CHANNEL_3 
#define OVRFLOW_ADC_CH ADC1_CHANNEL_6

#define A_SENSOR_PORT GPIOD
#define CURRENT_PIN   GPIO_PIN_3 // AIN3
#define BUTTONS_PIN   GPIO_PIN_2 // AIN4
#define OVRFLOW_PIN   GPIO_PIN_6 // AIN6

/* Digital Inputs configuration */
#define D_SENSOR_PORT     GPIOB
#define OPENDOOR_PIN      GPIO_PIN_5
#define PAPERLD_PHOTO_PIN GPIO_PIN_4

#define HANDSENCE         GPIOD, GPIO_PIN_4

/* Warning Outputs configuration */
#define S_LEDS_PORT (GPIOC)
#define SFYLED_PIN  (GPIO_PIN_7)
#define OVRLED_PIN  (GPIO_PIN_6)
#define HOTLED_PIN  (GPIO_PIN_5)
#define JAMLED_PIN  (GPIO_PIN_4)
#define TCHLED_PIN  (GPIO_PIN_3)

/* Actuator Outputs configuration */
#define ACTUATOR_PORT GPIOA
#define RELAY_PIN     GPIO_PIN_1
#define SIMISTOR_PIN  GPIO_PIN_2
#define ONLED_PIN     GPIO_PIN_3


void CLK_Config(void);
void GPIO_Config(void);
uint8_t ADC_Read(uint8_t ADC_Channel);

#ifdef DEBUG
void UART1_Config(void);

#define PUTCHAR_PROTOTYPE char putchar(char c)
#define GETCHAR_PROTOTYPE char getchar(void)
#endif // DEBUG

#endif // !__HW_DRIVER_H
