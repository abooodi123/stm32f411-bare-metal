/* Prints a message over USART2, which the on-board ST-LINK exposes as a
 * virtual COM port (115200 baud, 8-N-1). */
#include "uart.h"

int main(void)
{
	uart_init();

	while(1)
	{
		usart2_putString("Hello from STM32...\n");
	}
}
