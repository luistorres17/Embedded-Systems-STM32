#include <stm32f10x.h>

#define RCC_APB2ENR   (*(volatile uint32_t*)0x40021018)
#define GPIOC_CRH     (*(volatile uint32_t*)0x40011004)
#define GPIOC_BSRR    (*(volatile uint32_t*)0x40011010)

#define RCC_APB2ENR_IOPCEN   (1<<4)   // habilitar puerto C
#define RCC_APB2ENR_TIM1EN   (1<<11)  // habilitar TIM1

#define TIM1_CR1     (*(volatile uint32_t*)0x40012C00)
#define TIM1_SR      (*(volatile uint32_t*)0x40012C10)
#define TIM1_PSC     (*(volatile uint32_t*)0x40012C28)
#define TIM1_ARR     (*(volatile uint32_t*)0x40012C2C)
#define TIM1_CNT     (*(volatile uint32_t*)0x40012C24)

void delay_ms(uint16_t ms) {
    TIM1_PSC = 7200 - 1;   // 72MHz / 7200 = 10kHz (1 tick = 0.1 ms)
    TIM1_ARR = ms * 10;    // ms -> cuenta equivalente
    TIM1_CNT = 0;
    TIM1_CR1 |= 1;         // CEN = 1 (arranca contador)

    while(!(TIM1_SR & 1)) {}  // espera UIF = 1
    TIM1_SR &= ~1;            // limpia bandera
    TIM1_CR1 &= ~1;           // apaga contador
}

int main(void) {
    // 1. Habilitar reloj GPIOC y TIM1
    RCC_APB2ENR |= RCC_APB2ENR_IOPCEN | RCC_APB2ENR_TIM1EN;

    // 2. Configurar PC13 como salida push-pull
    GPIOC_CRH &= ~(0xF << 20); // limpia CNF y MODE en PC13
    GPIOC_CRH |=  (0x1 << 20); // salida 10MHz push-pull

    while(1) {
        GPIOC_BSRR = (1<<29);  // PC13 = 0 (LED ON en placas BluePill)
        delay_ms(500);

        GPIOC_BSRR = (1<<13);  // PC13 = 1 (LED OFF)
        delay_ms(500);
    }
}
