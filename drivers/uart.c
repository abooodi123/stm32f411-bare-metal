#include <stdint.h>
#include "uart.h"

/* ===============================
 * Clock & UART configuration
 * =============================== */
#define DBG_UART_BAUDRATE   115200U           // UART debug baud rate
#define SYS_FREQ            16000000U         // HSI default on STM32F411 = 16 MHz
#define APB1_CLK            SYS_FREQ          // APB1 clock (assuming no prescaler)

/* ===============================
 * Bit definitions
 * =============================== */
#define GPIOAEN             (1U << 0)         // RCC AHB1ENR: GPIOA clock enable
#define UART2EN             (1U << 17)        // RCC APB1ENR: USART2 clock enable
#define CR1_TEN             (1U << 3)         // USART_CR1: Transmitter enable
#define CR1_UEN             (1U << 13)        // USART_CR1: USART enable
#define SR_TXE              (1U << 7)         // USART_SR: TXE (Transmit Data Register Empty)

#define CR1_OVER8 (1U << 15)   // Oversampling: 0=16x, 1=8x
#define CR1_PCE   (1U << 10)   // Parity control enable
#define CR1_M     (1U << 12)   // Word length: 0=8-bit, 1=9-bit

/* ===============================
 * Memory-mapped I/O helpers
 * =============================== */
#define REG32(addr)         (*(volatile uint32_t *)(addr))

/* ===============================
 * Base addresses (STM32F411)
 * =============================== */
#define PERIPH_BASE         0x40000000UL
#define AHB1PERIPH_BASE     0x40020000UL
#define APB1PERIPH_BASE     0x40000000UL
#define RCC_BASE            0x40023800UL

/* ===============================
 * RCC registers
 * =============================== */
#define RCC_AHB1ENR         (RCC_BASE + 0x30UL)   // 0x40023830
#define RCC_APB1ENR         (RCC_BASE + 0x40UL)   // 0x40023840

/* ===============================
 * GPIOA registers
 * =============================== */
#define GPIOA_BASE          (AHB1PERIPH_BASE + 0x0000UL) // 0x40020000
#define GPIOA_MODER         (GPIOA_BASE + 0x00UL)        // Mode register
#define GPIOA_AFRL          (GPIOA_BASE + 0x20UL)        // AFRL: alternate function (pins 0..7)

/* ===============================
 * USART2 registers
 * =============================== */
/* NOTE: On STM32F411, USART2 base is 0x40004400 (on APB1)
 * Offsets: SR=0x00, DR=0x04, BRR=0x08, CR1=0x0C
 */
#define USART2_BASE         (APB1PERIPH_BASE + 0x4400UL) // 0x40004400
#define USART2_SR           (USART2_BASE + 0x00UL)
#define USART2_DR           (USART2_BASE + 0x04UL)
#define USART2_BRR          (USART2_BASE + 0x08UL)
#define USART2_CR1          (USART2_BASE + 0x0CUL)

/* ===============================
 * Local prototypes
 * =============================== */
static void     uart_set_baudrate(uint32_t periph_clk, uint32_t baudrate);
static uint16_t compute_uart_bd(uint32_t periph_clk, uint32_t baudrate);

void uart_init(void)
{
    /* 1) Enable clock access to GPIOA (RCC->AHB1ENR |= GPIOAEN) */
    REG32(RCC_AHB1ENR) |= GPIOAEN;

    /* 2) PA2 = USART2_TX
     *    Set PA2 mode to Alternate Function:
     *    MODER[5:4] = 10b  => clear bit4, set bit5
     *    (Avoid '|=' on the field unless you also clear conflicting bits first.)
     */
    REG32(GPIOA_MODER) &= ~(1U << 4);  // clear bit 4
    REG32(GPIOA_MODER) |=  (1U << 5);  // set   bit 5

    /* 3) Select AF7 (USART2) for PA2 in AFRL[11:8]
     *    AF7 = 0b0111 -> set bits 8,9,10; clear bit 11
     *    Tip: write only the field (mask then set) to avoid disturbing neighbors.
     */
    REG32(GPIOA_AFRL) &= ~(0xFU << 8); // clear AFRL bits for PA2
    REG32(GPIOA_AFRL) |=  (0x7U << 8); // set AF7

    /* 4) Enable clock access to USART2 (RCC->APB1ENR |= UART2EN) */
    REG32(RCC_APB1ENR) |= UART2EN;

    /* 5) Configure USART2 baud rate */
    uart_set_baudrate(APB1_CLK, DBG_UART_BAUDRATE);
	
	/* 5a) Force 16× oversampling, 8 data bits, no parity (match 115200 8-N-1) */
	REG32(USART2_CR1) &= ~(CR1_OVER8 | CR1_PCE | CR1_M);

    /* 6) Configure transfer direction: enable transmitter only (CR1.TE) */
    REG32(USART2_CR1) = CR1_TEN;   // write the field explicitly (overwrite safe here)

    /* 7) Enable USART module (CR1.UE) */
    REG32(USART2_CR1) |= CR1_UEN;  // now UE=1 while keeping TE=1
}

/* BRR divisor for 16x oversampling, rounded to nearest */
static uint16_t compute_uart_bd(uint32_t periph_clk, uint32_t baudrate)
{
    /* Rounded: (fclk + baud/2) / baud */
    return (uint16_t) ((periph_clk + (baudrate / 2U)) / baudrate);
}

static void uart_set_baudrate(uint32_t periph_clk, uint32_t baudrate)
{
    /* With 16x oversampling BRR holds the divider in sixteenths, so
     * BRR = round(fclk / baud). For 16 MHz and 115200 baud that is 139,
     * i.e. 115108 baud (-0.08 % error).
     */
    REG32(USART2_BRR) = compute_uart_bd(periph_clk, baudrate);
}

/* --------------------------------------------------------------------------
   Byte primitive (required):
   Sends exactly one byte. Blocks until DR is ready, then writes the byte.
   This is the only HW touch: a read of SR and a write to DR.
--------------------------------------------------------------------------- */
static inline void usart2_send8_blocking(uint8_t ch)
{
    /* Wait until DR is empty (TXE=1) so we won’t overwrite the previous byte. */
    while ((REG32(USART2_SR) & SR_TXE) == 0U) {
        /* spin */
    }
    /* Lower 8 bits are taken; HW starts shifting this byte out on TX */
    REG32(USART2_DR) = (uint32_t)(ch & 0xFF);
}

/* --------------------------------------------------------------------------
   Friendly character sender:
   - Adds a small terminal nicety: if you send '\n', it outputs "\r\n".
   - This makes most serial terminals show new lines properly.
--------------------------------------------------------------------------- */
static inline void usart2_putChar(char c)
{
    if (c == '\n') {
        usart2_send8_blocking('\r');
        usart2_send8_blocking('\n');
    } else {
        usart2_send8_blocking((uint8_t) c);
    }
}


void usart2_putString(const char *s)
{
	while(*s)               /* loop until the terminating '\0' */
		usart2_putChar(*s++);    /* send current char, then advance pointer */
}
