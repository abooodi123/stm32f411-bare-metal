#ifndef SYSTICK_H_
#define SYSTICK_H_

#include <stdint.h>

/* Blocks for delay_ms milliseconds. Assumes the 16 MHz reset clock (HSI). */
void systick_msec_delay(uint32_t delay_ms);

#endif /* SYSTICK_H_ */
