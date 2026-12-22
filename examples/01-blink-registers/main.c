/* Blinks the user LED (PA5) using register addresses built up by hand from the
 * STM32F411 memory map: peripheral base -> AHB1 bus -> RCC / GPIOA -> register. */

// define the base address of all the peripherals:  any peripherals address will be an offset/s of this base address. (0x4000_0000UL to  0x5FFF_FFFF)
#define PERIPH_BASE		    (0x40000000UL)

// Offset of AHB1. As PA5 pin is categorized within the GPIOA pins family, from the datasheet, we can find the connected bus system of targeted peripherals.
#define	AHB1_PERIPH_OFFSET 	(0x00020000UL)

// Base address for the Advanced High-performance Bus (AHB1) system, GPIOA peripheral, which is the one handles the GPIOA peripherals/pins
#define AHB1_PERIPH_BASE 	(PERIPH_BASE + AHB1_PERIPH_OFFSET)

// offset for the GPIOA peripherals, which is connected to the Advanced High-performance Bus (AHB1) system.
#define GPIOA_OFFSET 	    (0x0000UL)

// Base address for the GPIOA peripherals, which is connected to the Advanced High-performance Bus (AHB1) system.
#define GPIOA_BASE 	        (AHB1_PERIPH_BASE + GPIOA_OFFSET)

// Offset for the RCC(Reset and Clock Control) peripheral. It does Clock Gating: enable & disable the clock for each Bus system.
#define RCC_OFFSET 			(0x3800UL)

// Base address for the RCC, which is connected to the Advanced High-performance Bus (AHB1) system.
#define RCC_BASE			(AHB1_PERIPH_BASE + RCC_OFFSET)

/* Offset for the AHB1ENR. The RCC peripheral includes a specific register dedicated to enabling the clock for each Bus. The register responsible for controlling clock access to the AHB1 bus is named RCC_AHB1ENR (peripheral acronym + underscore + register acronym) => (RCC + _ + AHB1 Enable Register). This is just the convention of naming registers in the STM32 microcontroller*/
#define RCC_AHB1ENR_OFFSET 	(0x30UL)

// Address for the AHB1EN Register
#define RCC_AHB1ENR_ADDRESS	(volatile unsigned int *) (RCC_BASE + RCC_AHB1ENR_OFFSET)

// Offset for the GPIO port mode register (GPIOx_MODER) (x = A..E and H): It's a specialized register used for setting the mode of each GPIO pin.
#define GPIOX_MODER_OFFSET  (0x00UL)

// Address of the GPIOA mode register
#define GPIOA_MODER_ADDRESS (volatile unsigned int *) (GPIOA_BASE + GPIOX_MODER_OFFSET)

// Offset for the GPIO port output data register (ODR) (GPIOx_ODR) (x = A..E and H). it's used for controlling the output state (low = 0, high) of each GPIO pin
#define GPIOX_ODR_OFFSET 	(0x14UL)

// Address of the GPIOA Output Data Register (ODR).
#define GPIOA_ODR_ADDRESS   (volatile unsigned int *) (GPIOA_BASE + GPIOX_ODR_OFFSET)

// Bit mask for setting the bit of the AHB1 bus in the AHB1ENR (bit 0), which is the one handles the GPIOA pins.
#define GPIOAEN 			(1U << 0)

// Bit mask for PA5 in the output data register.
#define PIN5 				(1U << 5)

// Alias for PIN5 representing LED pin (PA5)
#define LED_PIN				PIN5


// Start of the Main function.

int main(void){
	*RCC_AHB1ENR_ADDRESS = *RCC_AHB1ENR_ADDRESS | GPIOAEN; 	   // Enable Clock access to GPIOA
	*GPIOA_MODER_ADDRESS = *GPIOA_MODER_ADDRESS | (1U << 10);  // Set bit 10 to 1
	*GPIOA_MODER_ADDRESS = *GPIOA_MODER_ADDRESS & ~(1U << 11); // Set bit 11 to 0

	// Start of infinite loop
	while(1){
		*GPIOA_ODR_ADDRESS = *GPIOA_ODR_ADDRESS ^LED_PIN; // toggle PA5(LED_PIN) by EXoring (Xor) 
		for(volatile int i = 0; i < 100000; i++) __asm__("nop");// do nothing, just for delay to allow us to see the blinking.
		// the loop index (i) is declared volatile so that the compiler doesn't remove it as it has no purpose or side-effect
	}
	return 0;
}
