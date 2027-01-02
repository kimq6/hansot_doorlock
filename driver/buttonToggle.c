#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <util/delay.h>

#include "buttonToggle.h"

volatile uint8_t extFlag = 0;

ISR(INT0_vect)
{
    extFlag = 1;
}

void backButton_INIT(void)
{
    DDRD &= ~(1 << PD0);

    PORTD |= (1 << PD0);

    EICRA |= (1 << ISC01);
    EICRA &= ~(1 << ISC00);

    EIFR = (1 << INTF0);

    EIMSK |= (1 << INT0);

    sei();
}

uint8_t backButton_PRESSED(void)
{
    uint8_t pressed;

    if (extFlag == 0)
    {
        return 0;
    }

    extFlag = 0;

    _delay_ms(50);

    pressed = (PIND & (1 << PD0)) == 0;

    return pressed;
}
