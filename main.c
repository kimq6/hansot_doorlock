#include "button44.h"
#include "motor.h"
#include "backButton.h"
#include "buzzer.h"
#include "timer.h"
#include "ultso.h"
#include "buttonToggle.h"
#include <avr/interrupt.h>
#include <string.h>

#define PW_MAX_LEN 9                        // 비밀번호 최대 길이
#define DOOR_UNLOCK_MS 3000UL               // 문 열림 유지 시간(ms)

int main()
{
    // 변수선언
    char password[PW_MAX_LEN + 1] = "1234"; // 비밀번호 저장할 배열
    size_t pw_len = strlen(password);       // 비밀번호 길이

    uint8_t button_matrix;              // 4x4 입력 하나 저장할 곳
    uint8_t door_status = 0;                // 0 = 잠김, 1 = 열림 유지 중

    BUTTON_cfg backbutton;                  // 후면버튼

    char keypad_input[10] = {0};            // 비번 입력을 저장할 배열 (Keypad_GetKey() 반환 문자 저장)
    size_t cap = sizeof(keypad_input) / sizeof(keypad_input[0]);    // 배열 길이 구한거
    size_t idx = 0;
    size_t pw_count = 0;                    // 현재 버퍼에 쌓인 유효 입력 수

    uint32_t unlock_start_ms = 0;           // 문이 열린 시각(ms)

    // Init
    Timer_Init();
    motor_init();
    Keypad_Init();
    buzzer_init();
    backbuttonInit(&backbutton, &backButton_DDR, &backButton_PIN, backButton_Num);
    backButton_PORT |= (1 << backButton_Num);
    sei();                                  // now_ms() 인터럽트 동작 활성화

    while(1)
    {
        uint32_t now = now_ms();            // 현재 시스템 틱(ms) 1회 조회
        buzzer_beep_end(now);                 // 유지 시간이 지난 비프음 종료

        // 버튼 입력 받아서 눌리면 부저를 울리고 keypad_input[] 안에 쓰기.
        button_matrix = Keypad_GetStatus();      // 평소 0, 전면 버튼이 눌리면 해당 문자 반환(채터링 방지 포함)

        if(button_matrix != 0)     // 버튼이 눌린 경우
        {
            buzzer_beep_start(now, 20);     // 20ms 비프음 시작

            if(button_matrix == '*')    // * 버튼이 눌린 경우에만 비밀번호 일치여부 확인
            {
                // 비밀번호 일치여부 확인
                if(pw_len > 0 && pw_count >= pw_len)       // 비밀번호가 있고 최소 길이만큼 입력됐을 때만 비교
                {
                    size_t i;                           // 루프 종료 후 일치 여부 확인용
                    for(i = 0; i < pw_len; i++)
                    {
                        size_t position = (idx + cap - pw_len + i) % cap;    // 최근 pw_len개 입력의 순방향 위치
                        if(keypad_input[position] != password[i])            // 입력 문자와 비밀번호 문자 직접 비교
                        {
                            break;                      // 틀려도 door_status는 건드리지 않음
                        }
                    }

                    if(i == pw_len)                     // 일치하는 경우
                    {
                        if(door_status == 0)
                        {
                            motor_unlock();             // 모터 열림으로
                        }
                        door_status = 1;                // 문 열림 상태 플래그
                        unlock_start_ms = now;          // 열림 타이머 시작
                    }
                }

                idx = 0;                        // 중복 해제 방지를 위해 버퍼 초기화
                pw_count = 0;                   // 비번 입력 길이 초기화
                memset(keypad_input, 0, sizeof(keypad_input));
            }
            else                                // keypad_input[] 배열의 idx번째에 누른 키값을 저장
            {
                keypad_input[idx] = (char)button_matrix;
                idx = (idx + 1) % cap;          // 초과되면 idx를 0으로 되돌려서 가장 오래된 값을 덮어쓰게 하기.
                if(pw_count < cap)
                {
                    pw_count++;                 // 비번 입력 길이++
                }
            }
        }

        if(backbuttonGetState(&backbutton) == ACT_PUSH)             // 뒤쪽 버튼 눌리면
        {
            if(door_status == 0)
            {
                motor_unlock();                 // 열림 상태로 변경
                door_status = 1;
                unlock_start_ms = now;
            }
            else
            {
                motor_lock();                   // 열린 상태에서 다시 누르면 닫힘(토글)
                door_status = 0;
            }
        }

        // door_status 검사 후 논블로킹 자동 잠금
        if(door_status == 1 && (now - unlock_start_ms) >= DOOR_UNLOCK_MS)
        {
            motor_lock();                       // 모터 닫힘으로(근접 센서 이용해서 닫힘상태 확인되면 바꾸기)
            door_status = 0;                    // door_status 초기화
        }
    }
}