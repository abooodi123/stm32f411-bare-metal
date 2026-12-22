# STM32F411 Bare-Metal C

Firmware for the STM32F411RE (Arm Cortex-M4) built from scratch: a linker script, startup code, Makefiles and drivers for GPIO, SysTick, TIM2 and USART2. There is no HAL, no RTOS and no C library; the only outside code is the CMSIS headers that name the registers. Each example fits in under 600 bytes of flash.

**Built with:** C, GNU Arm toolchain, GNU Make, OpenOCD, NUCLEO-F411RE

## What's inside

| Example | What it does | Peripherals | Flash (bytes) |
|---|---|---|---:|
| [`01-blink-registers`](examples/01-blink-registers) | Blinks the LED using addresses built up from the memory map | RCC, GPIO | 260 |
| [`02-blink-cmsis`](examples/02-blink-cmsis) | The same blink using the CMSIS register structs | RCC, GPIO | 252 |
| [`03-button-led`](examples/03-button-led) | Lights the LED while the user button is held | GPIO input, BSRR | 424 |
| [`04-systick-delay`](examples/04-systick-delay) | Toggles the LED every 500 ms with a SysTick delay | SysTick | 504 |
| [`05-tim2-timebase`](examples/05-tim2-timebase) | Toggles the LED once per second from a hardware timer | TIM2 | 504 |
| [`06-uart-tx`](examples/06-uart-tx) | Prints text to a serial terminal | USART2 | 564 |

Sizes include the vector table and startup code, built with GCC 13.2.

## How it works

### From reset to `main()`

![Reset_Handler copies .data from flash to SRAM, clears .bss and calls main](docs/boot.svg)

The Cortex-M4 loads its stack pointer and reset vector from the start of flash. [`stm32_ls.ld`](common/stm32_ls.ld) places the vector table there and exports the section boundaries. `Reset_Handler` in [`stm32f411_startup.c`](common/stm32f411_startup.c) uses them to copy `.data` from flash to SRAM and clear `.bss`, then calls `main()`.

### Clock and timing

The examples run from the 16 MHz internal oscillator (HSI), which is the default after reset. All timing values are derived from it:

| Driver | Setting | Result |
|---|---|---|
| SysTick | reload = 16000 - 1 | 1 ms tick |
| TIM2 | prescaler 1600, period 10000 | 1 s update event |
| USART2 | BRR = 139 | 115,108 baud (-0.08% from 115,200) |

### GPIO

`led_on()` and `led_off()` write to `BSRR`, which sets or clears a pin in a single write without a read-modify-write of `ODR`.

## Pin map

| Function | Pin | Notes |
|---|---|---|
| User LED (LD2) | PA5 | Active high |
| User button (B1) | PC13 | Active low |
| USART2 TX | PA2 | AF7, routed to the ST-LINK virtual COM port |

## Build and flash

Requires `arm-none-eabi-gcc`, GNU Make (from a Unix-like shell such as Git Bash or MSYS2 on Windows) and OpenOCD.

```sh
make                              # build every example

cd examples/06-uart-tx
make                              # build one example
make flash                        # program the board through the on-board ST-LINK
```

For the UART example, open the board's COM port at 115200 baud, 8 data bits, no parity, 1 stop bit.

## Repository layout

```
common/       Linker script, startup code and shared build rules
drivers/      GPIO, SysTick, TIM2 and USART2 drivers
examples/     One folder per example, each with its own main.c and Makefile
third_party/  CMSIS headers from Arm and STMicroelectronics
```

## Limitations

- The drivers poll and block. No example uses interrupts, so the vector table lists only the first system exceptions.
- The UART driver only transmits.

## Third-party code

The headers in `third_party/cmsis` belong to Arm and STMicroelectronics and are distributed under the [Apache 2.0 license](third_party/cmsis/LICENSE.txt).
