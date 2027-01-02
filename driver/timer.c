#include "timer.h"

static volatile uint32_t systemTick = 0;

void Timer_Init()
{
    TCCR0 = 0x00;
    TCNT0 = 0x00;
    OCR0 = 249;

    TIFR |= (1<<OCF0);
    TIMSK |= (1<<OCIE0);    // CTC 인터럽트 활성화

    TCCR0 |= (1<<WGM01) | (1<<CS02) | (1<<CS00);    // CTC, 분주비 64
}

ISR(TIMER0_COMP_vect)
{
    systemTick++;
}

uint32_t now_ms()
{
    uint32_t ms;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)   // 변수 읽기가 끝나면 이전 인터럽트 허용상태를 복귀시켜줌
    {
        ms = systemTick;
    }
    return ms;
}
