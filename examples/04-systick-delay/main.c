/* Toggles the LED every 500 ms using a SysTick-based blocking delay. */
#include "gpio.h"
#include "systick.h"

int main(void)
{
	led_init();

	while(1)
	{
		systick_msec_delay(500);
		led_toggle();
	}
}
