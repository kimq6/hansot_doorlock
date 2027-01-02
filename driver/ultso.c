#include "ultso.h"


void UltSo_Init()
{
    TRIG_DDR |= (1 << TRIG_PIN);  // PC5 출력 설정 (TRIG)
    ECHO_DDR &= ~(1 << ECHO_PIN); // PC6 입력 설정 (ECHO)

    TRIG_PORT &= ~(1 << TRIG_PIN); // TRIG LOW

    // Timer1 초기화
    TCCR1A = 0x00;
    TCCR1B = 0x00;
    TCNT1 = 0;
}


int UltSo_read()
{
    uint16_t pulse_time;

    // ECHO가 이미 HIGH라면 측정 오류
    if (PINC & (1 << ECHO_PIN))
        return -1;

    // 1. 초음파 발사
    TRIG_PORT |= (1 << TRIG_PIN);
    _delay_us(10);
    TRIG_PORT &= ~(1 << TRIG_PIN);

    // 2. Timer1 시작
    TCNT1 = 0;
    TCCR1B = (1 << CS11);  // 분주비 8

    // 3. ECHO가 HIGH가 될 때까지 대기
    while (!(PINC & (1 << ECHO_PIN)))
    {
        if (TCNT1 >= 60000)
        {
            TCCR1B = 0;
            return -1;
        }
    }

    // 4. ECHO가 HIGH가 된 순간 카운터 초기화
    TCNT1 = 0;

    // 5. ECHO가 LOW가 될 때까지 대기
    while (PINC & (1 << ECHO_PIN))
    {
        if (TCNT1 >= 60000)
        {
            TCCR1B = 0;
            return -1;
        }
    }

    // 6. 측정된 카운터 값 저장
    pulse_time = TCNT1;

    // 7. Timer1 정지
    TCCR1B = 0;

    // 8. 왕복 시간을 거리(mm)로 변환
    return (int16_t)(((uint32_t)pulse_time * 8575UL + 50000UL) / 100000UL);
}