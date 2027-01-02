#include <avr/io.h>
#include "buzzer.h"

static uint32_t beep_start_ms = 0;      // 비프음 시작 시각(ms)
static uint32_t beep_duration_ms = 0;   // 비프음 유지 시간(ms)
static uint8_t beep_active = 0;         // 1 = 울리는 중, 0 = 정지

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

void buzzer_beep_start(uint32_t now_ms, uint32_t duration_ms)
{
    beep_start_ms = now_ms;
    beep_duration_ms = duration_ms;
    beep_active = 1;
    buzzer_on();
}

void buzzer_beep_end(uint32_t now_ms)
{
    if (beep_active && ((now_ms - beep_start_ms) >= beep_duration_ms))
    {
        buzzer_off();
        beep_active = 0;
    }
}