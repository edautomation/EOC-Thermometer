#include "hal_mcu.h"

#include "intrinsics.h"
#include "msp430fr4133.h"
#include "pmm.h"
#include "wdt_a.h"

#include <msp430.h>

#define GIE_MASK (1 << 3)  // See reference manual CPU status register

static volatile uint16_t gie_before_critical_section_ = 0;

static void init_gpios(void)
{
    /* All pins to output */
    P1DIR = 0xFF;
    P2DIR = 0xFF;
    P3DIR = 0xFF;
    P4DIR = 0xFF;
    P5DIR = 0xFF;
    P6DIR = 0xFF;
    P7DIR = 0xFF;
    P8DIR = 0xFF;

    /* Set to GPIO */
    P1SEL0 = 0x00;
    P2SEL0 = 0x00;
    P3SEL0 = 0x00;
    P4SEL0 = 0x00;
    P5SEL0 = 0x00;
    P6SEL0 = 0x00;
    P7SEL0 = 0x00;
    P8SEL0 = 0x00;

    /* Set outputs to low */
    P1OUT = 0x00;
    P2OUT = 0x00;
    P3OUT = 0x00;
    P4OUT = 0x00;
    P5OUT = 0x00;
    P6OUT = 0x00;
    P7OUT = 0x00;
    P8OUT = 0x00;
}

void ENTER_CRITICAL_SECTION(void)
{
    // Store the value of the GIE mask so we know if we need to re-enable the
    // interrupts at the end of the critical section.
    gie_before_critical_section_ = (__get_SR_register() & GIE_MASK);
    __disable_interrupt();

    // DINT must be executed at least one instruction
    // before the uninterruptible code
    __no_operation();
}

void EXIT_CRITICAL_SECTION(void)
{
    // Only enable interrupts if they were enabled before.
    // Otherwise we might nest interrupts if this function is
    // called from within an interrupt
    if (gie_before_critical_section_)
    {
        __enable_interrupt();
    }
}

void hal_mcu_init_clocks(void)
{
    PMM_unlockLPM5();  // not worth having its own function, so put here
    init_gpios();      // idem

    P4SEL0 |= BIT1 + BIT2;  // Select pins 4.1 and 4.2 as crystal functions
    do
    {
        CSCTL7 &= ~(XT1OFFG + DCOFFG);  // Clear XT1 and DCO fault flag
        SFRIFG1 &= ~OFIFG;
    } while (SFRIFG1 & OFIFG);  // Test oscillator fault flag
    CSCTL4 = SELA__XT1CLK;  // IMPORTANT Select ACLK = XT1 = 32768Hz
}

void hal_mcu_enable_interrupts(void)
{
    __enable_interrupt();
}

void hal_mcu_disable_interrupts(void)
{
    __disable_interrupt();
}

void hal_mcu_wdg_init(void)
{
    // 16s timeout
    WDT_A_initWatchdogTimer(WDT_A_BASE, WDT_A_CLOCKSOURCE_ACLK, WDT_A_CLOCKDIVIDER_512K);
}

void hal_mcu_wdg_start(void)
{
    WDT_A_resetTimer(WDT_A_BASE);
    WDT_A_start(WDT_A_BASE);
}

void hal_mcu_wdg_stop(void)
{
    WDT_A_hold(WDT_A_BASE);
}

void hal_mcu_wdg_service(void)
{
    WDT_A_resetTimer(WDT_A_BASE);
}

void hal_mcu_doze(void)
{
    __bis_SR_register(LPM0_bits | GIE);
}

void hal_mcu_sleep(void)
{
    // Might enter another mode depending on clocks being used
    // Atomically set GIE and sleep bits
    __bis_SR_register(LPM3_bits | GIE);
}
