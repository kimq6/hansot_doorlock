#include "button44.h"


// Keypad 초기화
void Keypad_Init(void)
{
    // JTAG 비활성화: PORT F를 사용하는 경우 Bit 7에 JTAG에 해당하는 핀이 존재하므로 활성화 또는 비활성화 해야 하는 과정
    // 비활성화하기 위해서는 1로 설정해야 하며 그러기 위해서는 2번 설정해야 한다. 
    // MCUCSR |= (1 << JTD);
    // MCUCSR |= (1 << JTD);

    keypad_DDR = 0xF0;    // 1111 0000 C1~C4를 연결한 PF0~PF3은 입력(0) R1~R4를 연결한 PF4~PF7은 출력(1)
    keypad_PORT = 0xFF;   // 1111 1111 DDRF에서 설정한 값에 따라 역할이 달라진다. PF0~PF3 : 풀업 회로 활성화, PF4~PF7 : HIGH 상태
}


// Keypad 버튼 확인
char Keypad_GetKey(void)
{
    char keypad[4][4] =
    {
        {'A', '3', '2', '1'},
        {'B', '6', '5', '4'},
        {'C', '9', '8', '7'},
        {'D', '#', '0', '*'}
    };  // C1~C4를 PF3~PF0 순으로 연결했기 때문에 순서가 반대로 됨.

    for(uint8_t row = 0; row < 4; row++)
    {
        keypad_PORT = 0xFF;

        keypad_PORT &= ~(1 << (row + 4));

        _delay_ms(1);

        for(uint8_t col = 0; col < 4; col++)
        {
            if(!(keypad_PIN & (1 << col)))
            {
                keypad_PORT = 0xFF;

                return keypad[row][col];
            }
        }
    }   // 확인하는 순서 : (row 0, col 0) -> (row 0, col 1) -> (row 0, col 2) -> ... -> (row 3, col 2) -> (row 3, col 3)

    return 0;   // 버튼을 안눌렀을 때 아무것도 아닌 상태를 반환.
}

char Keypad_GetStatus(void)
{
    static uint8_t prevState = 0; // 이전 상태 기억 (0: 안 눌림, 1: 눌림)
    char key = Keypad_GetKey();

    if (key != 0 && prevState == 0)         // 누르고 있고 이전 상태가 0이라면
    {
        _delay_ms(20); // 채터링(지터링) 안정화 대기
        
        // 20ms 후에도 여전히 같은 키가 눌려있는지 재확인
        if (Keypad_GetKey() == key)
        {
            prevState = 1;  // 눌림 상태로 변경
            return key;  // 최종 확정된 키 값 반환
        }
    }
    else if (key == 0 && prevState == 1)        // 땠고 이전 상태가 0이라면
    {
        _delay_ms(20); // 손을 뗄 때 발생하는 채터링 방지
        
        if (Keypad_GetKey() == 0)
        {
            prevState = 0; // 다시 안 눌림 상태로 복귀
        }
    }

    return 0; // 새로 눌린 키가 없으면 0 반환
}