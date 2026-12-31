#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

void ATmega_Init();                     // ATmega init(DDR, PORT 등 설정)

void motor_angle(int angle);            // 서보모터 각도 조절하는 함수

int button_read();                      // 4x4 버튼이 눌리면 눌린 부분에 해당하는 숫자를 반환하는 함수
int button_back_read();                 // 뒤쪽 텍타일 버튼이 눌리면 1, 평소에 0

int main()
{
    const char *password = "1234";      // 비밀번호

    uint8_t button_matrix_4x4;
    uint8_t button_back;

    ATmega_Init();
    motor_angle(0);       // 모터 잠금으로
    
    // 비번 입력을 저장할 배열
    int keypad_input[10] = {0};
    size_t cap = sizeof(keypad_input) / sizeof(keypad_input[0]);    // 배열 길이 구한거
    size_t idx = 0;                 // 작업ㅇㅅㅇ

    while(1)
    {
        button_matrix_4x4 = button_read();      // 평소 0, 전면 버튼이 눌리면 해당 숫자를 보냄.(16까지)
        button_back = button_back_read();       // 평소 0, 눌리면 1로

        if(button_matrix_4x4 > 0 && button_matrix_4x4 <= 16)     // button_matrix_4x4 에 버튼이 눌린 경우
        {
            keypad_input[idx] = button_matrix_4x4;
            idx = (idx + 1) % cap;              // 초과되면 idx를 0으로 되돌려서 가장 오래된 값을 덮어쓰게 하기.
        }

        if(keypad_input == *password)           // 비번이 일치하면
        {
            motor_angle(90);                    // 모터 열림으로
        }

        if(button_back == 1);                   // 뒤쪽 버튼 눌리면
        {
            motor_angle(90);                    // 모터 열림으로
        }
    }
}
