#include "backButton.h"

void led_Init(LED_tbl *led)
{
    *(led->port - 1) |= (1 << led->pinNumber);  // PORTC 바로 앞 주소가 DDRC -> 0번 비트를 1 = PC0 이 출력
}

void ledOn(LED_tbl *led)
{
    *(led->port) |= (1 << led->pinNumber);      // PORTC 의 0번 비트만 1 -> PC0 이 5V or 연산 LED 켜짐
}

void ledOff(LED_tbl *led)
{
    *(led->port) &= ~(1 << led->pinNumber);     // PORTC 의 0번 비트만 0 -> PC0 이 0V and 연산 LED 꺼짐
}

volatile uint8_t extFlag = 0;   // ISR 이 1 로 바꾸고 main 이 0 으로 되돌림.

void extInt_Init()
{
    DDRD  &= ~(1 << PD0);                   // PD0 을 입력으로 설정
    PORTD |=  (1 << PD0);                   // PD0 의 안에 대기 상태

    EICRA |= (1 << ISC01) | (1 << ISC00);   // 둘 다 1 이면 버튼에서 손을 뗄 때 출력
    EIFR   = (1 << INTF0);                  // 남아 있을 수 있는 INT0 플래그를 지움 (1 을 써야 지워짐)
    EIMSK |= (1 << INT0);                   // INT0 켜기
}

ISR(INT0_vect)
{
    extFlag = 1;                            // 신호가 왔다는 표시만 남기고 바로 끝냄
}

int main()
{
    LED_tbl led;                            // LED 1개의 정보를 담을 구조체 변수
    led.port = &PORTC;                      // LED 를 PORTC 에 연결
    led.pinNumber = 0;                      // 그중 0번을 설정
    led_Init(&led);                         // PC0 을 출력으로 설정

    uint8_t ledState = 0;                   // LED 의 현재 상태를 기억. 0: 꺼짐, 1: 켜짐

    extInt_Init();                          // PD0 과 INT0 설정
    sei();                                  // 인터럽트 허용

    while (1)
    {
        if (extFlag == 1)                   // ISR 이 표시를 남겼으면
        {
            _delay_ms(50);                  // 채터링 방지를 위한 디바운스 코드

            if ((PIND & (1 << PD0)) != 0)   // 지금 1 이면 진짜로 손을 뗀 것 (0 이면 누를 때 생긴 떨림이라 무시)
            {
                if (ledState == 0)          // 꺼져 있었으면
                {
                    ledOn(&led);            // 켜고
                    ledState = 1;           // 켜짐으로 기억
                }
                else                        // 켜져 있었으면
                {
                    ledOff(&led);           // 끄고
                    ledState = 0;           // 꺼짐으로 기억
                }
            }

            extFlag = 0;                   
        }
    }
}