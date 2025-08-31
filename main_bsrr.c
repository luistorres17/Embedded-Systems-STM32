#include <stm32f10x.h>

#define RCC_APB2ENR   (*(volatile uint32_t*)0x40021018)
#define GPIOC_CRH     (*(volatile uint32_t*)0x40011004)
#define GPIOC_BSRR    (*(volatile uint32_t*)0x40011010)

int main (void)
{
	int x;
	RCC_APB2ENR = RCC_APB2ENR|0x10;
	GPIOC_CRH |=~0x00F00000;
	GPIOC_CRH |=0x00500000;
	
	while(1){
		GPIOC_BSRR = 0x20000000; // 0010 0000 0000 0000 0000 0000 0000 0000
		for(x=0; x<200000; x++){}
		
		GPIOC_BSRR = 0x2000;
		for(x=0; x<200000; x++){} // 0000 0010 0000 0000 0000
	}
}