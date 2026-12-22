#ifndef GPIO_H_
#define GPIO_H_

#include <stdbool.h>

void led_init(void);        /* PA5 as output */
void led_on(void);          /* atomic set through BSRR */
void led_off(void);         /* atomic reset through BSRR */
void led_toggle(void);      /* read-modify-write of ODR */
void button_init(void);     /* PC13 as input */
bool get_btn_state(void);   /* true while the button is pressed (active low) */

#endif /* GPIO_H_ */
