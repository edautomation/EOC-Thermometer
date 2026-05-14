#include "hal_button.h"

#include "app_os.h"

#include "bsp.h"
#include "mcal_dio.h"

#include <msp430.h>

#include <stdint.h>

#define ACLK_FREQ_HZ         32768U
#define TICK_DURATION_MS     2U  // x 16bits => 32ms debouncing
#define TICK_DURATION_COUNTS ((ACLK_FREQ_HZ / 1000U) * TICK_DURATION_MS)
#define SHORT_PRESS_TICKS    (100U / TICK_DURATION_MS)

#define SHIFT_REG_FULL  ((uint16_t)0xFFFF)
#define SHIFT_REG_EMPTY ((uint16_t)0x0000)
#define SHIFT_REG_START ((uint16_t)0x0001)

typedef enum
{
    BTN_STATE_RELEASED,
    BTN_STATE_PRESSED,
    BTN_STATE_DEBOUNCED,
} button_state_t;

static volatile button_state_t state_ = BTN_STATE_RELEASED;
static volatile uint16_t shift_register_ = 0;

static void button_isr(void);

static void start_timer(void)
{
    TA0CTL |= TACLR;
    TA0CCTL0 &= ~CCIFG;  // Clear any previous compare interrupt flags
    TA0CTL |= MC_1;      // Count up to TA0CCR0
    TA0CCTL0 |= CCIE;    // Enable compare interrupt
}

static void stop_timer(void)
{
    TA0CTL &= ~MC_3;    // Stop timer
    TA0CCTL0 &= ~CCIE;  // Disable compare interrupt
}

static void enable_button_interrupt(void)
{
    mcal_dio_interrupt_enable(BSP_BUTTON_PORT, BSP_BUTTON_BIT,
                              MCAL_DIO_INT_EDGE_FALLING, button_isr);
}

static void disable_button_interrupt(void)
{
    mcal_dio_interrupt_disable(BSP_BUTTON_PORT, BSP_BUTTON_BIT);
}

static void update_shift_register(void)
{
    uint8_t is_pressed = mcal_dio_read(BSP_BUTTON_PORT, BSP_BUTTON_BIT) ? 1u : 0u;
    shift_register_ <<= 1;
    shift_register_ |= is_pressed;
}

static void exec_state_pressed(void)
{
    update_shift_register();
    if (shift_register_ == SHIFT_REG_FULL)
    {
        state_ = BTN_STATE_DEBOUNCED;
    }
    else if (shift_register_ == SHIFT_REG_EMPTY)
    {
        stop_timer();
        enable_button_interrupt();
        state_ = BTN_STATE_RELEASED;
    }
}

static void exec_state_debounced(void)
{
    static uint16_t duration = 0;
    duration++;
    update_shift_register();
    if (shift_register_ == SHIFT_REG_EMPTY)
    {
        if (duration > SHORT_PRESS_TICKS)
        {
            app_os_post(EVT_BUTTON_SHORT_PRESS);
        }

        // Prepare next press
        state_ = BTN_STATE_RELEASED;
        duration = 0;
        stop_timer();
        enable_button_interrupt();
    }
}

static void exec_button_state_machine(void)
{
    switch (state_)
    {
        case BTN_STATE_PRESSED:
            exec_state_pressed();
            break;
        case BTN_STATE_DEBOUNCED:
            exec_state_debounced();
            break;
        case BTN_STATE_RELEASED:
        // intentional fall-through
        default:
            break;
    }
}

static void button_isr(void)
{
    disable_button_interrupt();
    shift_register_ = SHIFT_REG_START;
    state_ = BTN_STATE_PRESSED;
    start_timer();
}

void hal_button_init(void)
{
    mcal_dio_configure_input(BSP_BUTTON_PORT, BSP_BUTTON_BIT,
                             MCAL_DIO_ACTIVE_LOW, MCAL_DIO_PULL_UP);
    enable_button_interrupt();

    // Configure timer with ACLK (active in LPM3), do not start it
    TA0CTL &= ~MC_3;         // Stop timer
    TA0CTL |= TASSEL__ACLK;  // ACLK = 32768Hz, stays on in LPM3
    TA0CCR0 = TICK_DURATION_COUNTS;
}

#pragma vector = TIMER0_A0_VECTOR
__interrupt void Timer0_A0_ISR(void)
{
    // No need to clear the interrupt flag, automatically done for CCR0
    exec_button_state_machine();
    __low_power_mode_off_on_exit();
}
