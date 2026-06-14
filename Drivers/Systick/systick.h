#ifndef _SYSTICK_H
#define _SYSTICK_H

//Using TIM4/6 as a timebase (cloning SysTick)
//Code does not rely on STM8S Standard Peripheral Library
//but it utilizes the STM8S.h file in the SPL
//TIMx prescaler configuration in systick.c

#include "stm8s.h"							//we use systick

/**
 * @defgroup hardware configuration
 * @brief hardware configuration
 *@{ 
 */
#define TIMx			TIM4					//use TIM4/TIM6 as systick
#define TIMx_PS			7						//prescaler = 2^TIMx_PS. [0..7]->[1x..128x]
#define F_CPU 2000000ul
/**
 @}
 */

void systick_init(void);
uint32_t systick_get_ticks(void);

//ticks per us - arduino styled function
#define cyclesPerMicrosecond()		(F_CPU / 1000000ul)
#define millis()					(systick_get_ticks() / (F_CPU / 1000))
#define micros()					(systick_get_ticks() / (F_CPU / 1000000ul))

void systick_delay_ms(uint32_t ms);
void systick_delay_us(uint32_t us);

#endif