/**
 ******************************************************************************
 * @file    main.c
 * @brief   PWM-Based DC Motor Speed Control
 *          STM32 Nucleo-F411RE Bare-Metal Firmware
 *
 * @details Configures TIM2 Channel 1 to generate a 1kHz PWM signal on PA5.
 *          PA5 is connected to the onboard LD2 LED on the Nucleo-F411RE,
 *          providing visual verification of PWM output without a motor.
 *
 *          PWM Parameters:
 *          - System Clock  : 100 MHz
 *          - Prescaler     : 99  → Timer clock = 1 MHz
 *          - Auto-Reload   : 999 → PWM frequency = 1 kHz
 *          - Duty Cycle    : 50% (CCR1 = 500)
 *
 *          Real-world context: Motor control firmware for a 24V BLDC hub motor
 *          AGV developed under Austech EnggFab Pvt. Ltd. industry project.
 *          PWM duty cycle maps directly to motor speed command via motor controller.
 *
 * @board   STM32 Nucleo-F411RE
 * @pin     PA5 (TIM2_CH1, Arduino D13, onboard LD2 LED)
 ******************************************************************************
 */

#include <stdint.h>
#include "stm32f411xe.h"

int main(void)
{
    /* -----------------------------------------------------------------------
     * STEP 1: Enable peripheral clocks
     * By default all peripherals are clock-gated (off) to save power.
     * We must enable the clock for GPIOA and TIM2 before using them.
     * ----------------------------------------------------------------------- */
    RCC->AHB1ENR |= (1 << 0);   // Bit 0: Enable GPIOA clock (AHB1 bus)
    RCC->APB1ENR |= (1 << 0);   // Bit 0: Enable TIM2 clock  (APB1 bus)

    /* -----------------------------------------------------------------------
     * STEP 2: Configure PA5 as Alternate Function (AF1 = TIM2_CH1)
     * GPIO pins can work in multiple modes. We set PA5 to Alternate Function
     * mode so TIM2 can directly drive the pin to produce PWM output.
     * ----------------------------------------------------------------------- */
    GPIOA->MODER  &= ~(3 << 10);   // Clear bits 11:10 (PA5 mode bits)
    GPIOA->MODER  |=  (2 << 10);   // Set bits 11:10 = 10 → Alternate Function mode
    GPIOA->AFR[0] &= ~(0xF << 20); // Clear AF bits for PA5 (bits 23:20)
    GPIOA->AFR[0] |=  (1 << 20);   // AF1 = TIM2 on STM32F411xE

    /* -----------------------------------------------------------------------
     * STEP 3: Configure TIM2 for 1kHz PWM output
     *
     * PWM Frequency calculation:
     *   Timer clock = System clock / (PSC + 1) = 100MHz / 100 = 1MHz
     *   PWM frequency = Timer clock / (ARR + 1) = 1MHz / 1000 = 1kHz
     *
     * Duty Cycle calculation:
     *   Duty cycle = CCR1 / (ARR + 1) = 500 / 1000 = 50%
     *   To change speed: adjust CCR1 (0 = 0%, 1000 = 100%)
     * ----------------------------------------------------------------------- */
    TIM2->PSC   = 99;           // Prescaler: divide 100MHz by 100 → 1MHz timer clock
    TIM2->ARR   = 999;          // Auto-reload: count 0-999 → 1kHz PWM period
    TIM2->CCR1  = 500;          // Compare value: 500/1000 = 50% duty cycle

    TIM2->CCMR1 &= ~(0xFF);     // Clear channel 1 mode bits
    TIM2->CCMR1 |=  (6 << 4);   // OC1M = 110 → PWM Mode 1 (high when CNT < CCR1)
    TIM2->CCMR1 |=  (1 << 3);   // OC1PE = 1  → Enable CCR1 preload register

    TIM2->CCER  |=  (1 << 0);   // CC1E = 1 → Enable TIM2 Channel 1 output
    TIM2->CR1   |=  (1 << 0);   // CEN  = 1 → Start TIM2 counter

    /* -----------------------------------------------------------------------
     * STEP 4: Infinite loop
     * Embedded systems must never exit main(). PWM runs automatically
     * in hardware — the CPU does not need to do anything further.
     * ----------------------------------------------------------------------- */
    for(;;);
}
