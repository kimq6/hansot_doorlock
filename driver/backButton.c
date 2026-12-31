// #include "backButton.h"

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
 
