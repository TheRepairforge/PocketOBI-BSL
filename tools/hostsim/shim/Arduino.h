// hostsim shim (PocketOBI-BSL): just enough of the Arduino core for the reset / decode / verdict
// modules to compile on a PC. Time and the TX pin are driven by reset_test_main.cpp.
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2
typedef uint8_t byte;
unsigned long millis();
void delay(unsigned long ms);
void delayMicroseconds(unsigned int us);
void pinMode(int pin, int mode);
void digitalWrite(int pin, int v);
int digitalRead(int pin);
