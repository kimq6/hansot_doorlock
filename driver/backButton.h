#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include <avr/interrupt.h>


#define LED_DDR     DDRC
#define LED_PORT    PORTC

#define backButton_DDR  DDRD
#define backButton_PORT PORTD

typedef struct
{
    volatile uint8_t *port;     // LED 가 연결된 PORTC 주소(포인터)
    uint8_t pinNumber;          // LED 가 연결된 핀 PC0
} LED_tbl;

void led_Init(LED_tbl *led);
void ledOn(LED_tbl *led);
void ledOff(LED_tbl *led);
