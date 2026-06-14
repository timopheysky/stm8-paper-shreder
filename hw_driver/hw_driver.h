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

/* Private define ------------------------------------------------------------*/
//#define DEBUG 1

/* Analog Inputs configuration */
#define CURRENT_ADC_CH ADC1_CHANNEL_4
#define BUTTONS_ADC_CH ADC1_CHANNEL_3

#define A_SENSOR_PORT  GPIOD
#define CURRENT_PIN    GPIO_PIN_3 // AIN4
#define BUTTONS_PIN    GPIO_PIN_2 // AIN3
#define BIN_FULL_PIN   GPIO_PIN_6 // AIN6, but used as digital input, refer to product datasheet for availability

/* Digital Inputs configuration */
#define D_SENSOR_PORT     GPIOB
#define OPENDOOR_PIN      GPIO_PIN_5
#define PAPERLD_PHOTO_PIN GPIO_PIN_4

#define HANDTOUCH         GPIOD, GPIO_PIN_4 //not used, but reserved for future use

/* Warning LEDs configuration */

typedef enum {
    LED_POWER_ON = 0,
    LED_DOOR_OPENED,
    LED_BIN_FULL,
    LED_OVERHEAT,
    LED_JAM,
    LED_SAFETY_TOUCH
} LedId_TypeDef;

typedef struct {
    GPIO_TypeDef *port;
    GPIO_Pin_TypeDef pin;
} LedHw_TypeDef;

typedef enum {
    BUTTON_NONE = 0,
    BUTTON_REVERSE,
    BUTTON_POWER
} ButtonId_TypeDef;

/* Actuator Outputs configuration */
#define ACTUATOR_PORT GPIOA
#define RELAY_PIN     GPIO_PIN_1 // motor forward-reverse
#define SIMISTOR_PIN  GPIO_PIN_2 // motor on-off

/*---Init---*/
void gpio_config(void);
void adc_init_all(void);

uint8_t adc_read(ADC1_Channel_TypeDef ADC_Channel);
ButtonId_TypeDef get_key_value(void);

void motor_start_shredding(void);
void motor_start_reverse(void);
void motor_stop(void);

void led_set(LedId_TypeDef led, uint8_t state);

#define CURRENT_OVERHEAT_THRESHOLD 10u  /* 5V: motor=25, tripped=0; adjust to 19 for 3.3V supply */

uint8_t is_door_open(void);
uint8_t is_paper_loaded(void);
uint8_t is_hand_sensed(void);
uint8_t is_bin_full(void);
uint8_t is_overheat(void);
uint8_t get_current_value(void);

#ifdef DEBUG
void uart1_config(void);

#define PUTCHAR_PROTOTYPE char putchar(char c)
#define GETCHAR_PROTOTYPE char getchar(void)
#endif // DEBUG

#endif // !__HW_DRIVER_H
