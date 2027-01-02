#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <util/atomic.h>

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define TRIG_DDR   DDRC
#define TRIG_PORT  PORTC
#define TRIG_PIN   PC5

#define ECHO_DDR   DDRC
#define ECHO_PORT  PORTC
#define ECHO_PIN   PC6


void UltSo_Init();
int UltSo_read();