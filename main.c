
#include <stdint.h>

void Reset_Handler(void);
void Default_Handler(void);


__attribute__((section(".isr_vector")))
void (* const vector_table[])(void) = {
    (void*)0x20005000,           // 0: Начальный указатель стека (64 KB RAM)
    Reset_Handler,               // 1: Reset Handler
    (void*)Default_Handler,      // 2: NMI
    (void*)Default_Handler,      // 3: Hard Fault
    (void*)Default_Handler,      // 4: MemManage
    (void*)Default_Handler,      // 5: BusFault
    (void*)Default_Handler,      // 6: UsageFault
    0, 0, 0, 0,                  // 7-10: Зарезервировано
    (void*)Default_Handler,      // 11: SVCall
    (void*)Default_Handler,      // 12: Debug Monitor
    0,                           // 13: Зарезервировано
    (void*)Default_Handler,      // 14: PendSV
    (void*)Default_Handler,      // 15: SysTick
    // Можно добавить остальные 67 IRQ, но для PicSimLab не нужно
};


#define RCC_APB2ENR   (*((volatile uint32_t*)0x40021018))
#define GPIOC_CRH     (*((volatile uint32_t*)0x40011004))
#define GPIOC_ODR     (*((volatile uint32_t*)0x4001100C))
#define GPIOA_CRL     (*((volatile uint32_t*)0x40010800))
#define GPIOA_IDR     (*((volatile uint32_t*)0x40010808))
#define GPIOA_ODR     (*((volatile uint32_t*)0x4001080C))


void delay(volatile uint32_t count) {
    while (count--) __asm__("nop");
}


void Default_Handler(void) {
    while (1);
}


void Reset_Handler(void) {

    RCC_APB2ENR |= (1 << 2) | (1 << 4);  // IOPAEN | IOPCEN


    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |=  (0x1 << 20);


    GPIOA_CRL &= ~((0xF << 0) | (0xF << 4));
    GPIOA_CRL |=  ((0x8 << 0) | (0x8 << 4));
    GPIOA_ODR |=  ((1 << 0) | (1 << 1));  // pull-up


    const uint32_t delays[] = {
        6400000, 3200000, 1600000, 800000, 400000, 200000, 100000,
         50000,   25000,   12500,   6250,   3125,   1563
    };
    const int NUM_LEVELS = 13;
    int index = 6;  // 1 Гц


    while (1) {
        GPIOC_ODR ^= (1 << 13);  // мигание

        for (uint32_t i = 0; i < delays[index]; i++) {
            // Кнопка A (PA0) — увеличить частоту
            if (!(GPIOA_IDR & (1 << 0))) {
                delay(10000);
                if (!(GPIOA_IDR & (1 << 0)) && index < NUM_LEVELS - 1) {
                    index++;
                    while (!(GPIOA_IDR & (1 << 0))) delay(1000);
                    break;
                }
                while (!(GPIOA_IDR & (1 << 0))) delay(1000);
            }

            // Кнопка C (PA1) — уменьшить частоту
            if (!(GPIOA_IDR & (1 << 1))) {
                delay(10000);
                if (!(GPIOA_IDR & (1 << 1)) && index > 0) {
                    index--;
                    while (!(GPIOA_IDR & (1 << 1))) delay(1000);
                    break;
                }
                while (!(GPIOA_IDR & (1 << 1))) delay(1000);
            }

            __asm__("nop");
        }
    }
}