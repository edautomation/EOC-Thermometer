#include "mcal_dio.h"

#include "gpio.h"

#include <msp430.h>

#include <stddef.h>

#define MAX_PORTS     (8U)  // Total number of GPIO ports on the MSP430FR4133.
#define MAX_IRQ_PORTS (2U)  // Only P1 and P2 have interrupt capability.
#define PINS_PER_PORT (8U)

// Bitmask per port: a set bit means the pin is active-high.
static uint8_t active_level_mask_[MAX_PORTS];

// Per-pin ISR callbacks for interrupt-capable ports only.
static void (*isr_cb_[MAX_IRQ_PORTS][PINS_PER_PORT])(void);

static uint8_t pin_to_index(uint16_t pin)
{
    uint8_t idx = 0U;
    while (((pin >> idx) & 1U) == 0U)
    {
        idx++;
    }
    return idx;
}

static bool is_active_high(uint8_t port, uint16_t pin)
{
    uint8_t pin_idx = pin_to_index(pin);
    return (bool)((active_level_mask_[port - 1U] >> pin_idx) & 1U);
}

void mcal_dio_configure_output(uint8_t port, uint16_t pin,
                               enum mcal_dio_active_level_t active_level)
{
    uint8_t port_idx = port - 1U;
    uint8_t pin_idx = pin_to_index(pin);

    if (active_level == MCAL_DIO_ACTIVE_HIGH)
    {
        active_level_mask_[port_idx] |= (uint8_t)(1U << pin_idx);
    }
    else
    {
        active_level_mask_[port_idx] &= (uint8_t)~(1U << pin_idx);
    }

    GPIO_setAsOutputPin(port, pin);

    // Initialise to inactive state.
    mcal_dio_clear(port, pin);
}

void mcal_dio_configure_input(uint8_t port, uint16_t pin,
                              enum mcal_dio_active_level_t active_level,
                              enum mcal_dio_pull_t pull)
{
    uint8_t port_idx = port - 1U;
    uint8_t pin_idx = pin_to_index(pin);

    if (active_level == MCAL_DIO_ACTIVE_HIGH)
    {
        active_level_mask_[port_idx] |= (uint8_t)(1U << pin_idx);
    }
    else
    {
        active_level_mask_[port_idx] &= (uint8_t)~(1U << pin_idx);
    }

    switch (pull)
    {
        case MCAL_DIO_PULL_UP:
            GPIO_setAsInputPinWithPullUpResistor(port, pin);
            break;
        case MCAL_DIO_PULL_DOWN:
            GPIO_setAsInputPinWithPullDownResistor(port, pin);
            break;
        default:
            GPIO_setAsInputPin(port, pin);
            break;
    }
}

void mcal_dio_set(uint8_t port, uint16_t pin)
{
    if (is_active_high(port, pin))
    {
        GPIO_setOutputHighOnPin(port, pin);
    }
    else
    {
        GPIO_setOutputLowOnPin(port, pin);
    }
}

void mcal_dio_clear(uint8_t port, uint16_t pin)
{
    if (is_active_high(port, pin))
    {
        GPIO_setOutputLowOnPin(port, pin);
    }
    else
    {
        GPIO_setOutputHighOnPin(port, pin);
    }
}

bool mcal_dio_read(uint8_t port, uint16_t pin)
{
    uint8_t physical = GPIO_getInputPinValue(port, pin);
    if (is_active_high(port, pin))
    {
        return physical == GPIO_INPUT_PIN_HIGH;
    }
    else
    {
        return physical == GPIO_INPUT_PIN_LOW;
    }
}

void mcal_dio_interrupt_enable(uint8_t port, uint16_t pin,
                               enum mcal_dio_int_edge_t edge,
                               void (*cb)(void))
{
    uint8_t port_idx = port - 1U;
    uint8_t pin_idx = pin_to_index(pin);

    isr_cb_[port_idx][pin_idx] = cb;

    GPIO_disableInterrupt(port, pin);
    GPIO_clearInterrupt(port, pin);

    if (edge == MCAL_DIO_INT_EDGE_RISING)
    {
        GPIO_selectInterruptEdge(port, pin, GPIO_LOW_TO_HIGH_TRANSITION);
    }
    else
    {
        GPIO_selectInterruptEdge(port, pin, GPIO_HIGH_TO_LOW_TRANSITION);
    }

    GPIO_enableInterrupt(port, pin);
}

void mcal_dio_interrupt_disable(uint8_t port, uint16_t pin)
{
    uint8_t port_idx = port - 1U;
    uint8_t pin_idx = pin_to_index(pin);

    GPIO_disableInterrupt(port, pin);
    GPIO_clearInterrupt(port, pin);
    isr_cb_[port_idx][pin_idx] = NULL;
}

static void port_isr_handler(uint8_t port)
{
    uint8_t port_idx = port - 1U;
    uint8_t pin_idx;

    for (pin_idx = 0U; pin_idx < PINS_PER_PORT; pin_idx++)
    {
        uint16_t pin = (uint16_t)(1U << pin_idx);

        if (GPIO_getInterruptStatus(port, pin) != 0U)
        {
            GPIO_clearInterrupt(port, pin);

            if (isr_cb_[port_idx][pin_idx] != NULL)
            {
                isr_cb_[port_idx][pin_idx]();
            }
        }
    }
}

#pragma vector = PORT1_VECTOR
__interrupt void port1_isr(void)
{
    port_isr_handler(GPIO_PORT_P1);
    __low_power_mode_off_on_exit();
}

#pragma vector = PORT2_VECTOR
__interrupt void port2_isr(void)
{
    port_isr_handler(GPIO_PORT_P2);
    __low_power_mode_off_on_exit();
}
