#include "funconfig.h"
#include "ch32fun.h"
#include <stdio.h>

#define RANDOM_STRENGTH 3
#include "ch32fun/extralibs/lib_rand.h"

#define __u32(x)	((uint32_t) (x))

#define NUM_LEDS __u32(12)

uint32_t ledPins[NUM_LEDS] = {PA1, PA2, PC0, PC1, PC2, PC3, PC4, PC6, PC7, PD4, PD5, PD6};

uint32_t rand_led = 0;

int main (void)
{
	SystemInit();
	funGpioInitAll();

	Delay_Ms(5000);		//	Programming delay to prevent locking out MCU
	
	for (uint32_t i = 0; i < NUM_LEDS; i++)
		funPinMode(ledPins[i], GPIO_Speed_10MHz | GPIO_CNF_OUT_PP);	//	Setup all pins as outputs
	
	RCC->APB1PCENR |= RCC_APB1Periph_PWR;	//	Enable power interface module clock
	RCC->RSTSCKR |= RCC_LSION;	//	Enable LSI osc
	while ((RCC->RSTSCKR & RCC_LSIRDY) == 0) {} 	

	EXTI->EVENR |= EXTI_Line9;	//	Enable auto wake
	EXTI->FTENR |= EXTI_Line9;

	PWR->AWUPSC |= PWR_AWU_Prescaler_4096;	//	Set PSC

	PWR->AWUWR &= ~0x3f;	//	Clear and re-set window compare value
	PWR->AWUWR |= 63;

	PWR->AWUCSR |= (1 << 1);	//	Enable AWU

	PWR->CTLR |= PWR_CTLR_PDDS;	//	Standby on power down & deep sleep on WFE

	PFIC->SCTLR |= (1 << 2);

	for (;;)
	{
		for (uint32_t i = 0; i < NUM_LEDS; i++)		//	Clear LEDs
			funDigitalWrite(ledPins[i], FUN_HIGH);
		
		rand_led = rand() & __u32(0x0f);	//	AND the RNG result to get the LSB (ie. values < 16)	

		if (rand_led >= NUM_LEDS) 
			rand_led =  NUM_LEDS - 1;

		funDigitalWrite(ledPins[rand_led], FUN_LOW);

		__WFE();	// Wait for Events & re-init system

		SystemInit();
	}
	
	return 0;
}
