#include <stm32f10x.h>

// Registros básicos
#define RCC_APB2ENR   (*(volatile uint32_t*)0x40021018)
#define GPIOC_CRH     (*(volatile uint32_t*)0x40011004)
#define GPIOC_BSRR    (*(volatile uint32_t*)0x40011010)

#define RCC_CR        (*(volatile uint32_t*)0x40021000)
#define RCC_CFGR      (*(volatile uint32_t*)0x40021004)
#define FLASH_ACR     (*(volatile uint32_t*)0x40022000)

// TIM1 registros
#define TIM1_CR1      (*(volatile uint32_t*)0x40012C00)
#define TIM1_SR       (*(volatile uint32_t*)0x40012C10)
#define TIM1_CNT      (*(volatile uint32_t*)0x40012C24)
#define TIM1_PSC      (*(volatile uint32_t*)0x40012C28)
#define TIM1_ARR      (*(volatile uint32_t*)0x40012C2C)

void delay_ms(uint16_t ms) {
    TIM1_PSC = 0x1C1F;        // 7200 - 1 = 0x1C1F ? 72 MHz / 7200 = 10 kHz (0.1 ms/tick)
    TIM1_ARR = ms * 10;       // cuentas necesarias
    TIM1_CNT = 0x0000;
    TIM1_CR1 |= 0x0001;       // CEN = 1 (enable)

    while (!(TIM1_SR & 0x0001)); // esperar UIF=1
    TIM1_SR &= ~0x0001;          // limpiar UIF
    TIM1_CR1 &= ~0x0001;         // apagar timer
}

int main(void) {
    // --- Configurar PLL a 72 MHz ---
    RCC_CR |= 0x00010000;              // HSEON
    while (!(RCC_CR & 0x00020000));    // esperar HSERDY

    FLASH_ACR |= 0x00000010;           // Prefetch enable
    FLASH_ACR &= ~0x00000007;          
    FLASH_ACR |= 0x00000002;           // LATENCY = 2 WS

    RCC_CFGR &= ~0x00F00000;
    RCC_CFGR |=  0x00700000;           // PLLMUL = x9
    RCC_CFGR |=  0x00010000;           // PLLSRC = HSE

    RCC_CR |= 0x01000000;              // PLLON
    while (!(RCC_CR & 0x02000000));    // esperar PLLRDY

    RCC_CFGR &= ~0x00000003;
    RCC_CFGR |=  0x00000002;           // SYSCLK = PLL
    while ((RCC_CFGR & 0x0000000C) != 0x00000008); // esperar SWS=PLL

    // --- GPIOC.13 como salida ---
    RCC_APB2ENR |= 0x00000010;         // IOPCEN
    GPIOC_CRH &= ~0x00F00000;          // limpiar CNF/MODE
    GPIOC_CRH |=  0x00100000;          // salida push-pull 10 MHz

    // --- Habilitar reloj TIM1 ---
    RCC_APB2ENR |= 0x00000800;         // TIM1EN

    // --- Bucle principal ---
    while (1) {
        GPIOC_BSRR = 0x20000000; // Reset PC13 (LED ON en BluePill)
        delay_ms(1000);

        GPIOC_BSRR = 0x00002000; // Set PC13 (LED OFF)
        delay_ms(500);
    }
}
