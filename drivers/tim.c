#include "tim.h"

#define TIM2_CLOCK_EN   (1U<<0)   /* RCC_APB1ENR: TIM2 clock enable */
#define CR1_CEN         (1U<<0)   /* TIM2_CR1: counter enable */

/* Configures TIM2 to raise its update flag once per second. */
void tim2_1hz_init(void)
{
	/*Enable clock access to TIM2*/
	RCC->APB1ENR |= TIM2_CLOCK_EN;

	/*Prescaler: 16 MHz / 1600 = 10 kHz timer clock*/
	TIM2->PSC = 1600 - 1;

	/*Auto-reload: 10,000 ticks at 10 kHz = 1 s*/
	TIM2->ARR = 10000 - 1;

	/*Clear counter*/
	TIM2->CNT = 0;

	/*Enable timer*/
	TIM2->CR1 = CR1_CEN;
}
