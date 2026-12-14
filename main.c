#include "funconfig.h"
#include "ch32fun.h"
#include <stdio.h>

#define RANDOM_STRENGTH 3
#include "ch32fun/extralibs/lib_rand.h"

#define NUM_LEDS 12

uint32_t ledPins[NUM_LEDS] = {PA1, PA2, PC0, PC1, PC2, PC3, PC4, PC6, PC7, PD4, PD5, PD6};

uint32_t rand_led;

int main (void)
{
	SystemInit();
	funGpioInitAll();
	
	for (uint32_t i = 0; i < NUM_LEDS; i++)
		funPinMode(ledPins[i], GPIO_Speed_10MHz | GPIO_CNF_OUT_PP);
	
	while (1)
	{
		
		for (uint32_t i = 0; i < NUM_LEDS; i++)		//	Clear LEDs
			funDigitalWrite(ledPins[i], FUN_HIGH);
		
		rand_led = rand() & 0x000f;

		if (rand_led > (uint32_t) NUM_LEDS) 
			rand_led = NUM_LEDS - 1;

		funDigitalWrite(ledPins[rand_led], FUN_LOW);

		Delay_Ms(500);
	}
	
	return 0;
}
