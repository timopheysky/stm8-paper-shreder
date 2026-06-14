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

#define BUTTON_ADC_ERROR 15u
#define BUTTON_DEBOUNCE_COUNT 10u

typedef struct {
    uint8_t adc_value;
    ButtonId_TypeDef button;
} ButtonAdcLevel_t;

static const ButtonAdcLevel_t button_adc_levels[] = {
    {255u, BUTTON_NONE},
    {127u,  BUTTON_REVERSE},
    {0u,    BUTTON_POWER},
};

static const LedHw_TypeDef led_hw_map[] = {
    [LED_POWER_ON]     = {GPIOA, GPIO_PIN_3},
    [LED_DOOR_OPENED]  = {GPIOC, GPIO_PIN_7},
    [LED_BIN_FULL]     = {GPIOC, GPIO_PIN_6},
    [LED_OVERHEAT]     = {GPIOC, GPIO_PIN_5},
    [LED_JAM]          = {GPIOC, GPIO_PIN_4},
    [LED_SAFETY_TOUCH] = {GPIOC, GPIO_PIN_3}};

void gpio_config(void)
{
    GPIO_DeInit(D_SENSOR_PORT);
    GPIO_DeInit(GPIOD);
    GPIO_Init(D_SENSOR_PORT, OPENDOOR_PIN,        GPIO_MODE_IN_FL_NO_IT);
    GPIO_Init(D_SENSOR_PORT, PAPERLD_PHOTO_PIN,  GPIO_MODE_IN_FL_NO_IT);
    GPIO_Init(A_SENSOR_PORT, BIN_FULL_PIN,        GPIO_MODE_IN_FL_NO_IT);
    GPIO_Init(HANDTOUCH,                          GPIO_MODE_IN_FL_NO_IT);

    GPIO_Init(GPIOC, GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIO_Init(ACTUATOR_PORT, RELAY_PIN | GPIO_PIN_3, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIO_Init(ACTUATOR_PORT, SIMISTOR_PIN, GPIO_MODE_OUT_OD_HIZ_SLOW);
}

void adc_init_all(void)
{
    ADC1_DeInit();
    ADC1_Init(ADC1_CONVERSIONMODE_SINGLE, BUTTONS_ADC_CH, ADC1_PRESSEL_FCPU_D2,
              ADC1_EXTTRIG_TIM, DISABLE, ADC1_ALIGN_LEFT, ADC1_SCHMITTTRIG_CHANNEL3, DISABLE);
}

uint8_t adc_read(ADC1_Channel_TypeDef ADC_Channel)
{
    uint8_t value;

    ADC1_Init(ADC1_CONVERSIONMODE_SINGLE, ADC_Channel, ADC1_PRESSEL_FCPU_D2,
              ADC1_EXTTRIG_TIM, DISABLE, ADC1_ALIGN_LEFT,
              (ADC1_SchmittTrigg_TypeDef)ADC_Channel, DISABLE);
    ADC1_StartConversion();
    while (!ADC1_GetFlagStatus(ADC1_FLAG_EOC));
    value = ADC1->DRH;
    ADC1_ClearFlag(ADC1_FLAG_EOC);

    return value;
}

static ButtonId_TypeDef get_button_by_adc_value(uint16_t value)
{
    uint8_t i;

    for (i = 0; i < (sizeof(button_adc_levels) / sizeof(button_adc_levels[0])); i++) {
        uint8_t target = button_adc_levels[i].adc_value;
        uint8_t low    = (uint8_t)((target > BUTTON_ADC_ERROR)              ? (target - BUTTON_ADC_ERROR) : 0u);
        uint8_t high   = (uint8_t)((target < (255u - BUTTON_ADC_ERROR))   ? (target + BUTTON_ADC_ERROR) : 255u);

        if ((value >= low) && (value <= high)) {
            return button_adc_levels[i].button;
        }
    }

    return BUTTON_NONE;
}

ButtonId_TypeDef get_key_value(void)
{
    static uint8_t count;
    static ButtonId_TypeDef stable_button   = BUTTON_NONE;
    static ButtonId_TypeDef debounce_button = BUTTON_NONE;
    ButtonId_TypeDef current_button;

    current_button = get_button_by_adc_value(adc_read(BUTTONS_ADC_CH));

    if (current_button != debounce_button) {
        count           = (uint8_t)0;
        debounce_button = current_button;
    } else if (count < BUTTON_DEBOUNCE_COUNT) {
        count++;
    }

    if ((count >= BUTTON_DEBOUNCE_COUNT) && (current_button != stable_button)) {
        stable_button = current_button;
    }

    return stable_button;
}

void motor_start_shredding(void)
{
    GPIO_WriteLow(ACTUATOR_PORT, RELAY_PIN);
    GPIO_WriteLow(ACTUATOR_PORT, SIMISTOR_PIN);
}

void motor_start_reverse(void)
{
    GPIO_WriteHigh(ACTUATOR_PORT, RELAY_PIN);
    GPIO_WriteLow(ACTUATOR_PORT, SIMISTOR_PIN);
}

void motor_stop(void)
{
    GPIO_WriteLow(ACTUATOR_PORT, RELAY_PIN);
    GPIO_WriteHigh(ACTUATOR_PORT, SIMISTOR_PIN);
}

void led_set(LedId_TypeDef led, uint8_t state)
{
    const LedHw_TypeDef *led_hw = &led_hw_map[led];
    if (state) {
        GPIO_WriteHigh(led_hw->port, led_hw->pin);
    } else {
        GPIO_WriteLow(led_hw->port, led_hw->pin);
    }
}

uint8_t is_door_open(void)
{
    return (uint8_t)(GPIO_ReadInputPin(D_SENSOR_PORT, OPENDOOR_PIN) != RESET);
}

uint8_t is_paper_loaded(void)
{
    return (uint8_t)(GPIO_ReadInputPin(D_SENSOR_PORT, PAPERLD_PHOTO_PIN) != RESET);
}

uint8_t is_hand_sensed(void)
{
    return (uint8_t)(GPIO_ReadInputPin(HANDTOUCH) != RESET);
}

uint8_t get_current_value(void)
{
    return adc_read(CURRENT_ADC_CH);
}

uint8_t is_overheat(void)
{
    return (uint8_t)(get_current_value() < CURRENT_OVERHEAT_THRESHOLD);
}

uint8_t is_bin_full(void)
{
    return (uint8_t)(GPIO_ReadInputPin(A_SENSOR_PORT, BIN_FULL_PIN) == RESET);
}

#ifdef DEBUG
void uart1_config(void)
{
    UART1_DeInit();
    UART1_Init((uint32_t)115200, UART1_WORDLENGTH_8D,
               UART1_STOPBITS_1, UART1_PARITY_NO,
               UART1_SYNCMODE_CLOCK_DISABLE, UART1_MODE_TX_ENABLE);
}

PUTCHAR_PROTOTYPE
{
    UART1_SendData8(c);
    while (UART1_GetFlagStatus(UART1_FLAG_TXE) == RESET);
    return (c);
}

GETCHAR_PROTOTYPE
{
#ifdef _COSMIC_
    char c = 0;
#else
    int c = 0;
#endif

    while (UART1_GetFlagStatus(UART1_FLAG_RXNE) == RESET);
    c = UART1_ReceiveData8();
    return (c);
}
#endif /* DEBUG */
