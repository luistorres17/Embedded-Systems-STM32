#include <stm32f10x.h>

#define RCC_APB2ENR   (*(volatile uint32_t*)0x40021018)
#define GPIOC_CRH     (*(volatile uint32_t*)0x40011004)
#define GPIOC_ODR   	(*(volatile uint32_t*)0x4001100C)

int main (void)
{
	int x;
	RCC_APB2ENR = RCC_APB2ENR|0x10;
	GPIOC_CRH |=~0x00F00000;
	GPIOC_CRH |=0x00500000;
	
	while(1){
		GPIOC_ODR &=0x00000000;
		for(x=0; x<200000; x++){}
		GPIOC_ODR |=0xFFFFFFFF;
		for(x=0; x<200000; x++){}
	}
}