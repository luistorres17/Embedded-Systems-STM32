#include <stm32f10x.h>

#define RCC_APB2ENR   (*(volatile uint32_t*)0x40021018)
#define GPIOC_CRH     (*(volatile uint32_t*)0x40011004)
#define GPIOA_CRL     (*(volatile uint32_t*)0x40010800)
#define GPIOA_ODR     (*(volatile uint32_t*)0x4001080C)
#define GPIOC_BSRR    (*(volatile uint32_t*)0x40011010)
#define GPIOA_IDR     (*(volatile uint32_t*)0x40010808)
	
int main(void)
{
    // Habilitar reloj para GPIOC y GPIOA
    RCC_APB2ENR |= 0x10;   // IOPCEN
    RCC_APB2ENR |= 0x4;    // IOPAEN
	
    // Configurar PA1 como entrada pull-up
    GPIOA_CRL &= ~0xF0;    // Limpiar bits 7:4
    GPIOA_CRL |=  0x80;    // Entrada pull-up/pull-down
    GPIOA_ODR |= 0x2;      // Pull-up activado

    // Configurar PC13 como salida push-pull 50 MHz
    GPIOC_CRH &= ~0xF00000; 
    GPIOC_CRH |=  0x300000; 
	
    while (1)
    {	
        if (GPIOA_IDR & 0x2)      // PA1 alto
        {       
            GPIOC_BSRR = 0x20000000; // Apagar LED
        }
        else
        {
            GPIOC_BSRR = 0x2000;     // Encender LED
        }
    }
}
