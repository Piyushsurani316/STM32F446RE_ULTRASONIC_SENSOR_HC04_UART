#include "stm32f4xx.h"
#include <stdio.h>

// Macros for trigger pin
#define Trig_high  GPIOA->BSRR = GPIO_BSRR_BS_0
#define Trig_low   GPIOA->BSRR = GPIO_BSRR_BR_0

uint32_t duration;
float distance;

// Function prototypes
void delaymS(uint32_t ms);
void delayuS(uint32_t us);
uint32_t read_echo(uint32_t timeout_us);
void USART1_Init(void);
void USART1_SendString(char *str);

int main(void)
{
    char buffer[50];

    // ---------------- GPIO ----------------
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN; // Enable GPIOA Clock

    // PA0 Output (TRIG)
    GPIOA->MODER &= ~(3<<0);
    GPIOA->MODER |= (1<<0);

    // PA1 Input (ECHO)
    GPIOA->MODER &= ~(3<<2);  // Input mode

    // ---------------- GPIOB for USART1 ----------------
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN; // Enable GPIOB Clock

    // PB6 = TX, PB7 = RX
    GPIOB->MODER &= ~((3<<12)|(3<<14)); // Clear mode
    GPIOB->MODER |= ((2<<12)|(2<<14));  // AF mode
    GPIOB->AFR[0] &= ~((0xF<<24)|(0xF<<28));
    GPIOB->AFR[0] |= ((7<<24)|(7<<28)); // AF7 = USART1

    // ---------------- TIM1 ----------------
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;  // Enable TIM1 clock
    TIM1->PSC = 16-1;                     // 16 MHz / 16 = 1 MHz → 1 µs per tick
    TIM1->ARR = 0xFFFF;                   // max auto-reload
    TIM1->CNT = 0;
    TIM1->CR1 = TIM_CR1_CEN;              // enable timer

    // ---------------- USART1 ----------------
    USART1_Init();

    while(1)
    {
        Trig_low;
        delayuS(4);       // short pause
        Trig_high;
        delayuS(10);      // 10 us pulse
        Trig_low;

        duration = read_echo(400000);      // measure ECHO duration in µs
        distance = duration / 58.0f;       // distance in cm

        sprintf(buffer, "Distance = %.2f cm\r\n", distance);
        USART1_SendString(buffer);

        delaymS(1000);    // 1 second between readings
    }
}

// ------------------- USART1 Init -------------------
void USART1_Init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN; // Enable USART1 clock

    USART1->BRR = 0x0683;                 // 16 MHz / 9600 baud
    USART1->CR1 |= USART_CR1_TE | USART_CR1_UE; // Enable TX and USART
}

// ------------------- Send String -------------------
void USART1_SendString(char *str)
{
    while(*str)
    {
        while(!(USART1->SR & USART_SR_TXE));
        USART1->DR = (*str++ & 0xFF);
    }
}

// ------------------- Millisecond delay -------------------
void delaymS(uint32_t ms)
{
    SysTick->LOAD = 16000-1;  // 16 MHz -> 1 ms
    SysTick->VAL = 0;
    SysTick->CTRL = 0x5;      // enable
    for(uint32_t i=0; i<ms; i++)
    {
        while(!(SysTick->CTRL & 0x10000)){ }
    }
    SysTick->CTRL = 0;
}

// ------------------- Microsecond delay -------------------
void delayuS(uint32_t us)
{
    for(uint32_t i=0;i<us;i++)
    {
        while(!(TIM1->SR & TIM_SR_UIF)){}  // wait for update event
        TIM1->SR &= ~TIM_SR_UIF;
    }
}

// ------------------- Read Echo -------------------
uint32_t read_echo(uint32_t timeout_us)
{
    TIM1->CNT = 0;

    // Wait for ECHO to go high
    while(!(GPIOA->IDR & GPIO_IDR_ID1))
    {
        if(TIM1->CNT > timeout_us) return 0; // timeout
    }

    TIM1->CNT = 0;  // reset timer to measure pulse width

    // Measure high time
    while(GPIOA->IDR & GPIO_IDR_ID1)
    {
        if(TIM1->CNT > timeout_us) return 0; // timeout
    }

    return TIM1->CNT;  // duration in µs
}
