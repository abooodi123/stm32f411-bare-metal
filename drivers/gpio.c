/* GPIO driver for the NUCLEO-F411RE user LED (PA5) and user button (PC13).
 * Registers are mapped with local structs instead of the CMSIS headers. */

#include "gpio.h"
#include <stdint.h>		// Include standard integer types header for fixed-width integer types
#include <stdbool.h>	// Include standard bool type headers


// 1: GPIO_TypeDef structure definition
typedef struct // typedef is a key word used to create an alias for the structure, allowing us to use GPIO_TypeDef as a type name later in the code.
{
/*volatile keyword indicates that the value of the variable can change at anytime,often due to hardware changes. The compiler should not optimize accesses to this variable.*/
  volatile uint32_t MODER;    /*offset: 0x00      */
  volatile uint32_t OTYPER;   /*offset: 0x04      */
  volatile uint32_t OSPEEDR;  /*offset: 0x08      */
  volatile uint32_t PUPDR;    /*offset: 0x0C      */
  volatile uint32_t IDR;      /*offset: 0x10      */
  volatile uint32_t ODR;      /*offset: 0x14      */
  volatile uint32_t BSRR;     /*offset: 0x18      */
  volatile uint32_t LCKR;     /*offset: 0x1C      */
  volatile uint32_t AFRL;     /*offset: 0x20	 */
  volatile uint32_t AFRH;     /*offset: 0x24 	 */

} GPIO_TypeDef;

// 2: RCC_TypeDef structure definition
typedef struct
{
  volatile uint32_t DUMMY[12];		/*padding is added to reach the offset 0x30. padding = (4 bytes * 12 = 48 bytes = 0x30 bytes offset)*/
  volatile uint32_t AHB1ENR;       /*This is the register used to enable clock access to peripherals within the AHB1 system. offset: 0x30*/

} RCC_TypeDef;


// 3: Base address definitions
#define 	RCC_BASE	0x40023800	/*This the base address of the RCC peripheral: Peripheral_base + AHB1_offset + RCC_offset */
#define 	GPIOA_BASE	0x40020000	/*This is the base address of GPIOA peripheral: Peripheral_base + AHB1_offset + GPIOA_offset */
#define		GPIOC_BASE	0x40020800	/*This is the base address of GPIOC peripheral: Peripheral_base + AHB1_offset + GPIOC_offset */	

// 4: Peripheral pointer definitions
#define GPIOA			((GPIO_TypeDef*) GPIOA_BASE)/*GPIOA_BASE is a pointer of type GPIO_TypeDef pointing at the first address in the GPIO_TypeDef struct.*/
#define GPIOC			((GPIO_TypeDef*) GPIOC_BASE)/*GPIOC_BASE is a pointer of type GPIO_TypeDef pointing at the first address in the GPIO_TypeDef struct.*/
#define RCC				((RCC_TypeDef*) RCC_BASE)	/*RCC_BASE is a pointer of type RCC_TypeDef pointing at the first address in the RCC_TypeDef struct.*/
#define GPIOA_CLOCK_EN	(1U << 0)					/*Bit mask for setting bit 0 in the AHB1ENR, which is the one handles the GPIOA/C pins.*/
#define GPIOC_CLOCK_EN	(1U << 2)					/*Bit mask for setting bit 2 in the AHB1ENR, which is the one handles the GPIOA/C pins.*/
#define LED_BS5			(1U << 5)     //Setting (Pin 5) in BSRR: The BSRR reg is divided into 2 sections each of 16 bits. The LOWER 16 bits are used to set		
#define LED_BR5			(1U << 21)					/*Bit Reset Pin 5: The upper 16 bits are used to reset GPIOx pins*/
#define BTN_PIN			(1U << 13)					/*Bit mask for setting the bit of the GPIOC pin PC13 in the GPIO port input data register (IDR).*/
#define LED_PIN			(1U << 5)					/*Bit mask for the PA5 bit in the ODR*/
									


void led_init(void){
	/*Enable Clock access to GPIOA*/
	RCC->AHB1ENR |=  GPIOA_CLOCK_EN;
	/*Set PA5 mode to output mode*/
	 GPIOA->MODER |= (1U<<10);  //  10: Set bit 10 to 1
	 GPIOA->MODER &= ~(1U<<11); //  11: Set bit 11 to 0
}


void led_on(void){
    // Write '1' to BSRR lower half → sets PA5 HIGH.
    // NOTE: Always use '=' here, NOT '|='.
    //   - BSRR is a write-only register: you cannot meaningfully read its value.
    //   - Using '|=' causes the compiler to do a read-modify-write,
    //     but the read part is undefined and not guaranteed to work.
    //   - With '=', only the '1' bit you write has effect; all '0's are ignored.
    GPIOA->BSRR = LED_BS5;
}

void led_off(void){
    // Write '1' to BSRR upper half → resets PA5 LOW.
    // NOTE: Do not use '|=' for the same reason explained above.
    // Assignment '=' is the correct way: only the '1' bit written matters.
    GPIOA->BSRR = LED_BR5;
}

void led_toggle(void){
	/*Toggle PA5 (LED pin)*/
	GPIOA->ODR ^= LED_PIN;
}

void button_init(void){
	/*Enable clock access to GPIOC*/
	RCC->AHB1ENR |= GPIOC_CLOCK_EN;
	
	/*Set PC13 as an input pin*/
	GPIOC->MODER &= ~(1U << 26);
	GPIOC->MODER &= ~(1U << 27);

}


bool get_btn_state(void){
	/*Note: BTN is active low: if pressed = low, if rested = high*/
	//inside the IDR, by default PC13 is 1 unless button is pressed to make it 0
	
	/*Check if button is pressed*/
	if(GPIOC->IDR & BTN_PIN ) //bitwise anding: 1001 & 0001 = 0001
		return false; // not pressed
	else
		return true; // pressed
	
}
