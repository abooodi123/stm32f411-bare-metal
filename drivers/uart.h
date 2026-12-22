#ifndef UART_H_
#define UART_H_

void uart_init(void);                     /* USART2 TX on PA2, 115200 8-N-1 */
void usart2_putString(const char *s);     /* blocking; expands '\n' to "\r\n" */

#endif /* UART_H_ */
