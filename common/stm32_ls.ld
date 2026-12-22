/*Obj 1: Specifying SRAM the firmware's entry point*/
ENTRY(Reset_Handler)	/*1-this directive specifies the entry point of the program, which is the first piece of code to execute upon reset. */
						/*2-Reset_Handler is the symbol name which is mapped to an address representing the address of Reset_Handler function.*/
						/*3-It's responsible for initializing the system after reset and jumping to the main program. */
						/*4-It shall be implemented in the startup code file.*/
					 
					 
/*Obj 2: Detailing the available memory sections*/
MEMORY
{
	FLASH(rx): ORIGIN = 0x08000000, LENGTH = 512k
	SRAM(rwx): ORIGIN = 0x20000000, LENGTH = 128k
}


_estack = ORIGIN(SRAM) + LENGTH(SRAM);	/*1-Symbol Creation: over here, we are creating a symbol called _estack.*/
										/*2-Since it's a symbol, then it's for sure just an address.*/
										/*3-It's gonna be set to the end of the SRAM memory region, and use it to initialize the stack pointer reg.*/


/*Obj 3: Specifying the necessary heap and stack sizes*/

__max_heap_size  = 0x200;	/*The maximum heap size: 512 bytes*/
__max_stack_size = 0x400;	/*The maximum stack size: 1024 bytes*/


/*Obj 4: Defining output sections*/

SECTIONS /*Within this directive curly brackets, all output memory sections are defined*/
{
	.text : /*the starting address is left to the linker to figure but for the .text section it should be 0x08000000*/
	{
		. = ALIGN(4);		/*1-the dot (.) represents the location counter that keeps track of the current memory address.*/
							/*2-The linker use this address to place sections of output file during the linking process*/
							/*3-Over all, This directive, ALIGN(4), aligns the start of the .text section on a 4-byte boundary*/

		*(.isr_vector_tbl)	/*merge all .isr_vector_tbl sections of input files into the current location in the .text section*/
		*(.text*)			/*merge all .text sections of input files into the current location in the .text section*/
		*(.rodata*)			/*merge all .rodata sections of input files into the current location in the .text section*/
		
		. = ALIGN(4);		/*1-Again, This directive ensures that the end of the section is aligned to a 4-byte boundary*/
							/*2-We used it again to align the end of the section, ensuring that the next section starts on an aligned boundary*/
							
		_etext = .;			/*1-this symbol, _etext, is defined to mark the end of the .text section.*/
							/*2-We will use this symbol as a pointer to the end of the .text section in our startup file */
							
	} > FLASH					/*This directive specifies that the .text section should be placed in the FLASH memory segment as was defined above*/

	.data :
	{
		. = ALIGN(4);	/* Make sure the beginning of .data section is aligned to a word/4 bytes*/
		
		_sdata = .;		/*1-Create a global symbol to hold the start of data section.*/
						/*2-This symbol, precisely an address, will be used as a pointer to the start of the .data section in our startup file*/
						
		*(.data)		/*All .data sections in all input files are to merged in the this output .data section in this file*/
		. = ALIGN(4);	/*Make sure the end of .data section is aligned to a word/4 bytes*/
		
		_edata = .;		/*1-Create a global symbol to hold the end of data section*/
						/*2-This symbol, precisely an address, will be used as a pointer to the end of the .data section in our startup file*/

	} > SRAM AT > FLASH	/*1-This directive specifies the LMA and VMA of the .data section*/	/*>(vma) AT> (lma)*/
						/*2-SRAM indicates that the section should be located in SRAM, allowing read and write access at runtime*/
						/*3-AT> FLASH tells the linker that although the section is placed in SRAM for execution, its initial values should be stored in FLASH*/
	
	/*1-this section holds uninitialized global and static variables that will be initialized to zero in our startup file*/
	/*2-This zero-initialization ensures that all variables in this section begin with a known state*/
	/*3-This will contribute to our firmware's stability and predictability*/
	.bss :
	{
		. = ALIGN(4);	/* Make sure the beginning of .bss section is aligned to a word/4 bytes*/
		
		_sbss = .;		/*1-Create a global symbol to hold the start of bss section.*/
						/*2-This symbol, precisely an address, will be used as a pointer to the start of the .bss section in our startup file*/

		*(.bss)			/*All .bss sections in all input files are to merged in the this output .bss section in this file*/
		. = ALIGN(4);	/*Make sure the end of .bss section is aligned to a word/4 bytes*/
		
		_ebss = .;		/*1-Create a global symbol to hold the end of bss section*/
						/*2-This symbol, precisely an address, will be used as a pointer to the end of the .data section in our startup file*/

	} > SRAM				/*This directive specifies that the .bss section should be placed in the SRAM memory segment as was defined above*/
}
