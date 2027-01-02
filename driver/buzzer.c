#include <avr/io.h>
#include <util/delay.h>
#include "buzzer.h"

void buzzer_init(void)
{
    DDRB |= (1 << PB6);
    PORTB &= ~(1 << PB6);
}

void buzzer_on(void)
{
    PORTB |= (1 << PB6);
}

void buzzer_off(void)
{
    PORTB &= ~(1 << PB6);
}

void buzzer_beep(unsigned int time)
{
    buzzer_on();
    _delay_ms(time);
    buzzer_off();
}
