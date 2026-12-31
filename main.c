// #include <stdio.h>
// #include <stdint.h>
// #include <stdbool.h>

// #include <avr/io.h>
// #include <util/delay.h>
// #include <avr/interrupt.h>

// //#include "motor.h"

// #define backButton_PORT PORTA   // 버튼이 연결된 포트    
// #define backButton_DDR  DDRA    // 버튼이 연결된 포트 A의 방향 설정 레지스터
// #define backButton_PIN  PINA    // 버튼이 연결된 포트 A의 입력 상태 읽기 레지스터
// #define backButton_TOG   0      // 버튼을 PA0 에 연결 (반대쪽은 GND)

// #define MOTOR_DDR    DDRC
// #define MOTOR_PORT   PORTC
// #define MOTOR_PIN    0      // 모터 드라이버 입력을 PC0 에 연결

// enum {PUSHED, RELEASED};
// enum {NO_ACT, ACT_PUSH, ACT_RELEASE};

// typedef struct
// {
//     volatile uint8_t *ddr;
//     volatile uint8_t *pin;
//     uint8_t btnPin;
//     uint8_t prevState;
// } BUTTON_cfg;
 
// void buttonInit(BUTTON_cfg *button, volatile uint8_t *ddr, volatile uint8_t *pin, uint8_t pinNum)
// {
//     button->ddr = ddr;
//     button->pin = pin;
//     button->btnPin = pinNum;
//     button->prevState = RELEASED;               // 아무것도 안 누른 상태로 시작
 
//     *button->ddr &= ~(1 << button->btnPin);     // 버튼 핀을 입력으로 설정
// }
 
// uint8_t buttonGetState(BUTTON_cfg *button)
// {
//     uint8_t currState = *button->pin & (1 << button->btnPin);         // 버튼의 상태를 읽어옴
 
//     if ((currState == PUSHED) && (button->prevState == RELEASED))     // 안 누른 상태에서 누르면
//     {
//         _delay_ms(50);                  // 채터링 방지를 위한 디바운스 코드
//         button->prevState = PUSHED;
//         return ACT_PUSH;
//     }
//     else if ((currState != PUSHED) && (button->prevState == PUSHED))  // 누른 상태에서 손을 떼면
//     {
//         _delay_ms(50);                  // 디바운스 코드
//         button->prevState = RELEASED;
//         return ACT_RELEASE;
//     }
 
//     return NO_ACT;                      // 변화 없음
// }
 
// int main(void)
// {
//     BUTTON_cfg btnTog;
 
//     // 모터: 꺼진 상태(LOW)로 만든 다음 출력으로 설정
//     MOTOR_PORT &= ~(1 << MOTOR_PIN);
//     MOTOR_DDR  |=  (1 << MOTOR_PIN);
 
//     // 버튼: 입력으로 설정하고 내부 풀업 켜기 (평소 1, 누르면 0)
//     buttonInit(&btnTog, &backButton_DDR, &backButton_PIN, backButton_TOG);
//     backButton_PORT |= (1 << backButton_TOG);
//     _delay_ms(1);                       // 풀업 전압이 안정될 때까지 잠깐 대기
 
//     while (1)
//     {
//         if (buttonGetState(&btnTog) == ACT_PUSH)    // 버튼을 누르는 순간 한 번만
//         {
//             MOTOR_PORT ^= (1 << MOTOR_PIN);         // 모터 상태 반전: 꺼짐 <-> 켜짐
//         }
//     }
// }



#include <avr/io.h>         // AVR GPIO 및 하드웨어 레지스터 정의
#include <stdint.h>         // uint8_t 자료형 정의
#include <util/delay.h>     // _delay_ms() 함수 사용
#include <avr/interrupt.h>  // ISR(), sei() 사용

typedef struct
{
    volatile uint8_t *port;     // LED 가 연결된 PORT 레지스터의 주소 (여기서는 PORTC)
    uint8_t pinNumber;          // LED 가 연결된 핀 번호 (여기서는 0 -> PC0)
} LED_tbl;

void led_Init(LED_tbl *led)
{
    *(led->port - 1) |= (1 << led->pinNumber);  // PORTC 바로 앞 주소가 DDRC -> 0번 비트를 1 로 -> PC0 이 출력
}

void ledOn(LED_tbl *led)
{
    *(led->port) |= (1 << led->pinNumber);      // PORTC 의 0번 비트만 1 -> PC0 이 5V -> LED 켜짐
}

void ledOff(LED_tbl *led)
{
    *(led->port) &= ~(1 << led->pinNumber);     // PORTC 의 0번 비트만 0 -> PC0 이 0V -> LED 꺼짐
}

volatile uint8_t extFlag = 0;   // ISR 이 1 로 바꾸고 main 이 0 으로 되돌림. volatile 이라 매번 새로 읽음

void extInt_Init()
{
    DDRD  &= ~(1 << PD0);                   // PD0 을 입력으로 설정 (INT0 은 PD0 에 고정)
    PORTD |=  (1 << PD0);                   // PD0 의 내부 풀업 켜기 -> 평소 1 (노트에 없어서 추가한 줄)

    EICRA |= (1 << ISC01) | (1 << ISC00);   // 둘 다 1 이면 상승 엣지 -> 버튼에서 손을 뗄 때 걸림
    EIFR   = (1 << INTF0);                  // 남아 있을 수 있는 INT0 플래그를 지움 (1 을 써야 지워짐)
    EIMSK |= (1 << INT0);                   // INT0 켜기
}

// ───── INT0 이 걸리면 자동으로 실행 [명령어 사전 10번] ─────
ISR(INT0_vect)
{
    extFlag = 1;                            // 신호가 왔다는 표시만 남기고 바로 끝냄
}

int main()
{
    LED_tbl led;                            // LED 1개의 정보를 담을 구조체 변수     [수업 9]
    led.port = &PORTC;                      // LED 를 포트 C 에 연결
    led.pinNumber = 0;                      // 그중 0번 핀(PC0)
    led_Init(&led);                         // PC0 을 출력으로 설정

    uint8_t ledState = 0;                   // LED 의 현재 상태를 기억. 0: 꺼짐, 1: 켜짐

    extInt_Init();                          // PD0 과 INT0 설정
    sei();                                  // 전역적으로 인터럽트 허용              [수업 13]

    while (1)
    {
        if (extFlag == 1)                   // ISR 이 표시를 남겼으면                [수업 13]
        {
            _delay_ms(50);                  // 채터링 방지를 위한 디바운스 코드      [수업 11]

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

            extFlag = 0;                    // 표시를 지우고 다음 신호를 기다림 (떨리는 동안 다시 선 표시도 함께 지워짐)
        }
    }
}

// #include <avr/io.h>
// #include <stdint.h>
// #include <util/delay.h>

// #include "extint.h"

// uint8_t FND_Number[] =
// {
//     0x7e, 0x12, 0xbc, 0xb6, 0xd2, 0xe6, 0xee, 0x72, 0xfe, 0xf2
// };


// int main(void)
// {
//     DDRA = 0xFF;        // FND 연결 자리

//     extInt_Init();
//     sei();              // 전역 인터럽트 활성화

//     uint8_t fndCount = 0;

//     while (1)
//     {
//         fndCount = extIntGetCount();

//         PORTA = (uint8_t)FND_Number[fndCount];
//     }
// }