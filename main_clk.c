#include <stm32f10x.h>

// Registros
#define RCC_APB2ENR   (*(volatile uint32_t*)0x40021018)
#define GPIOC_CRH     (*(volatile uint32_t*)0x40011004)
#define GPIOC_BSRR    (*(volatile uint32_t*)0x40011010)
#define RCC_CR     		(*(volatile uint32_t*)0x40021000)
#define RCC_CFGR   		(*(volatile uint32_t*)0x40021004)
#define FLASH_ACR    	(*(volatile uint32_t*)0x40022000)

int main (void)
{
	RCC_CR |= 0x00010000;        // HSEON = 1 (bit 16)
	while (!(RCC_CR & 0x00020000)); // Esperar HSERDY = 1 (bit 17)
	
	FLASH_ACR |= 0x10;           // Prefetch enable (bit 4)
	FLASH_ACR &= ~0x7;           // Limpiar LATENCY[2:0]
	FLASH_ACR |= 0x2;            // LATENCY = 2 wait states
	
	RCC_CFGR &= ~0x00F00000;     // Limpiar PLLMUL[21:18]
	RCC_CFGR |= 0x00700000;      // PLLMUL = x9 (0x7)
	RCC_CFGR |= 0x00010000;      // PLLSRC = HSE
	
	
	RCC_CR |= 0x01000000;        // PLLON (bit 24)
	while (!(RCC_CR & 0x02000000)); // Esperar PLLRDY (bit 25)
	
	RCC_CFGR &= ~0x3;            // Limpiar SW[1:0]
	RCC_CFGR |= 0x2;             // SW = 10 ? PLL como SYSCLK
	while ((RCC_CFGR & 0xC) != 0x8); // Esperar SWS = 10
	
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