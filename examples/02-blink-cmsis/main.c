/* The same blink as 01-blink-registers, written with the CMSIS device header:
 * RCC and GPIOA are pointers to register structs instead of raw addresses. */

#include "stm32f4xx.h"

#define GPIOAEN     (1U << 0)   /* RCC_AHB1ENR: GPIOA clock enable */
#define LED_PIN     (1U << 5)   /* PA5 in the output data register */

int main(void)
{
	/*Enable clock access to GPIOA*/
	RCC->AHB1ENR |= GPIOAEN;

	/*Set PA5 to output mode: MODER[11:10] = 01*/
	GPIOA->MODER |= (1U<<10);
	GPIOA->MODER &= ~(1U<<11);

	while(1)
	{
		/*Toggle PA5*/
		GPIOA->ODR ^= LED_PIN;

		/*Simple delay; volatile keeps the compiler from removing the loop*/
		for(volatile int i=0;i<1000000;i++){}
	}
}
