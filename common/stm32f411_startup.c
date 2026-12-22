/* Startup code for the STM32F411: vector table and Reset_Handler.
 * Reset_Handler copies .data to SRAM, clears .bss, then calls main(). */

#include <stdint.h>

/* Symbols defined in the linker script. Only their addresses are meaningful. */
extern uint32_t _estack;	//This is the initial top of the stack. this value is loaded into the main SP reg early in the startup process.
extern uint32_t _etext ;	//This marks the end of the executable code section and the start of the data sections stored in Flash memory.		
extern uint32_t _sdata ;	//Represents the start address of the initialized data section in SRAM.
extern uint32_t _edata ;	//Represents the end address of the initialized data section in SRAM.
extern uint32_t _sbss  ;	//mark the start address of the uninitialized data section (bss section) in SRAM
extern uint32_t _ebss  ;	//mark the end address of the uninitialized data section (bss section) in SRAM


/*Function prototypes and attributes*/
void Reset_Handler(void);
int main(void);

/* Each handler is a weak alias of Default_Handler, so application code can
 * override one simply by defining a function with the same name. */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));

void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));

void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));


/* Vector table, placed at the start of flash (0x08000000) by the linker script.
 * Word 0 is the initial main stack pointer; word 1 is the reset vector.
 * Only the first system exceptions are listed because no example enables
 * interrupts. Peripheral IRQs would need the full table from RM0383. */
uint32_t vector_tbl[] __attribute__((section(".isr_vector_tbl"))) = {
	(uint32_t)&_estack,
	(uint32_t)&Reset_Handler,
	(uint32_t)&NMI_Handler,
	(uint32_t)&HardFault_Handler,
	(uint32_t)&MemManage_Handler,
};

/* Default handler that enters an infinite loop */


void Default_Handler(void)
{
	while(1)
	{
		
	}
}

/* Reset Handler: The job of Reset_Handler is to prepare the system before executing the main application. */
void Reset_Handler(void)
{
    uint32_t data_size_bytes = (uint32_t)&_edata - (uint32_t)&_sdata;
    uint32_t bss_size_bytes  = (uint32_t)&_ebss  - (uint32_t)&_sbss;

    uint32_t *p_src  = (uint32_t *)&_etext;  /* FLASH init values for .data */
    uint32_t *p_dest = (uint32_t *)&_sdata;  /* SRAM destination */

    /* Copy .data (word-by-word) */
    for (uint32_t i = 0; i < (data_size_bytes / 4U); ++i) {
        *p_dest++ = *p_src++;
    }

    /* Zero .bss (word-by-word) */
    p_dest = (uint32_t *)&_sbss;
    for (uint32_t i = 0; i < (bss_size_bytes / 4U); ++i) {
        *p_dest++ = 0U;
    }

    /* jump to main */
    main();
}
