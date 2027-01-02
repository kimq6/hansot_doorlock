#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include "uart0_int.h"

#define keypad_DDR          DDRE
#define keypad_PORT         PORTE
#define keypad_PIN          PINE

void Keypad_Init(void);
char Keypad_GetKey(void);
char Keypad_GetStatus(void);
