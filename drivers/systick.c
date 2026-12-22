#include "systick.h"


/*==============================================================================
   Implementation of SysTick-based millisecond delay
   All register addresses, bit positions, and behavioral details used here
   are taken directly from the ARM Cortex-M4 Devices Generic User Guide.
   Registers are accessed directly, without the CMSIS headers.
==============================================================================*/

/*------------------------------------------------------------------------------
   SysTick Register Addresses
   These are memory-mapped addresses for the Cortex-M SysTick timer. 
   Each address corresponds to a 32-bit register controlling SysTick behavior.
------------------------------------------------------------------------------*/
#define SYST_CSR_ADDR   (0xE000E010UL)  // Control and Status Register
#define SYST_RVR_ADDR   (0xE000E014UL)  // Reload Value Register
#define SYST_CVR_ADDR   (0xE000E018UL)  // Current Value Register
#define SYST_CALIB_ADDR (0xE000E01CUL)  // Calibration Value Register (not used here)

/*------------------------------------------------------------------------------
   Volatile Register Access
   Casting the raw addresses into pointers to `volatile uint32_t` ensures:
   1. Every read and write really happens at the hardware register,
      not optimized away by the compiler.
   2. The compiler won’t reorder or cache these operations, 
      which is critical since the hardware changes them outside program control.
------------------------------------------------------------------------------*/
#define SYST_CSR (*(volatile uint32_t *)SYST_CSR_ADDR)
#define SYST_RVR (*(volatile uint32_t *)SYST_RVR_ADDR)
#define SYST_CVR (*(volatile uint32_t *)SYST_CVR_ADDR)
// #define SYST_CALIB (*(volatile uint32_t *)SYST_CALIB_ADDR) // unused here

/*------------------------------------------------------------------------------
   Bit Definitions for SYST_CSR (Control and Status Register)
   - CSR_ENABLE (bit 0):     Enables the counter when set to 1.
   - CSR_TICKINT (bit 1):    Enables SysTick exception interrupt (not used here).
   - CSR_CLKSOURCE (bit 2):  Selects the clock source:
                                0 = External reference clock (AHB/8),
                                1 = Processor clock (AHB).
   - CSR_COUNTFLAG (bit 16): Returns 1 when the counter wraps to 0.
                             This bit is automatically cleared *on read*.
------------------------------------------------------------------------------*/
#define CSR_ENABLE     (1u << 0)
#define CSR_TICKINT    (1u << 1)
#define CSR_CLKSOURCE  (1u << 2) 
#define CSR_COUNTFLAG  (1u << 16)

/*------------------------------------------------------------------------------
   Timer Reload Value for 1 millisecond
   With a system clock of 16 MHz:
   - Each cycle = 1/16,000,000 seconds = 62.5 ns
   - For 1 ms, we need 1,000,000 ns / 62.5 ns = 16,000 cycles
   - Since SysTick counts from RELOAD down to 0 inclusive,
     we must program RELOAD = (desired cycles - 1).
   Thus: RELOAD = 16000 - 1.
------------------------------------------------------------------------------*/
#define ONE_MSEC_LOAD  (16000U)

/*------------------------------------------------------------------------------
   Function: systick_msec_delay
   Purpose : Generates a blocking delay of `delay_ms` milliseconds 
             using the ARM Cortex-M SysTick timer.
   Arguments:
      delay_ms - number of milliseconds to block execution.
   Behavior:
      - Programs SysTick for a 1ms tick interval.
      - Repeats waiting for COUNTFLAG `delay_ms` times.
      - Disables SysTick afterwards (leaving no side-effects).
------------------------------------------------------------------------------*/
void systick_msec_delay(uint32_t delay_ms)
{
    /* Step 1: Program the reload register.
       This determines how many clock cycles elapse before the timer wraps.
       Here, we set it for exactly 1 millisecond. */
    SYST_RVR = ONE_MSEC_LOAD - 1u;

    /* Step 2: Reset the current value register.
       Writing any value clears both the current counter and COUNTFLAG.
       This ensures we always start fresh without leftover state. */
    SYST_CVR = 0u;

    /* Step 3: Configure and enable SysTick.
       - Select processor clock (fastest and most accurate source).
       - Enable the counter.
       NOTE: We use direct assignment (not |=) because reading SYST_CSR 
       clears COUNTFLAG. If we did a read-modify-write, we could accidentally 
       acknowledge and lose a pending tick. */
    SYST_CSR = CSR_CLKSOURCE | CSR_ENABLE; //100 | 001 = 101 clk source + enable

    /* Step 4: Delay loop.
       For each millisecond requested:
       - Wait until COUNTFLAG is set, which means the timer wrapped once.
       - Reading COUNTFLAG here clears it, arming for the next iteration. */
    for (uint32_t i = 0; i < delay_ms; ++i) {
		
        while ((SYST_CSR & CSR_COUNTFLAG) == 0u) {
            /* Busy-wait until 1ms has elapsed */
        }
		
    }

    /* Step 5: Disable SysTick.
       This stops the counter and returns the system to a clean state.
       (Optional: If you want SysTick left running, remove this line.) */
    SYST_CSR = 0u;
}
