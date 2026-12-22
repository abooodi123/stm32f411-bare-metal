/* Lights the LED while the user button (PC13, active low) is held down. */
#include "gpio.h"

int main(void)
{
	led_init();
	button_init();

	while(1)
	{
		if(get_btn_state())
			led_on();
		else
			led_off();
	}
}
