#ifndef TIM_H_
#define TIM_H_

#include "stm32f4xx.h"   /* CMSIS device header: register structs for the STM32F411xE */

#define SR_UIF  (1U<<0)  /* Update interrupt flag in TIMx_SR: set by hardware when the counter wraps at ARR */

void tim2_1hz_init(void);

#endif /* TIM_H_ */
