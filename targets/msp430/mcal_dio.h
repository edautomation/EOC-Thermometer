#ifndef MCAL_DIO_H_
#define MCAL_DIO_H_

#include <stdbool.h>
#include <stdint.h>

enum mcal_dio_active_level_t
{
    MCAL_DIO_ACTIVE_HIGH,
    MCAL_DIO_ACTIVE_LOW,
};

enum mcal_dio_pull_t
{
    MCAL_DIO_PULL_NONE,
    MCAL_DIO_PULL_UP,
    MCAL_DIO_PULL_DOWN,
};

enum mcal_dio_int_edge_t
{
    MCAL_DIO_INT_EDGE_RISING,
    MCAL_DIO_INT_EDGE_FALLING,
};

void mcal_dio_configure_output(uint8_t port, uint16_t pin, enum mcal_dio_active_level_t active_level);
void mcal_dio_configure_input(uint8_t port, uint16_t pin, enum mcal_dio_active_level_t active_level, enum mcal_dio_pull_t pull);
void mcal_dio_set(uint8_t port, uint16_t pin);
void mcal_dio_clear(uint8_t port, uint16_t pin);
bool mcal_dio_read(uint8_t port, uint16_t pin);
void mcal_dio_interrupt_enable(uint8_t port, uint16_t pin, enum mcal_dio_int_edge_t edge, void (*cb)(void));
void mcal_dio_interrupt_disable(uint8_t port, uint16_t pin);

#endif  // MCAL_DIO_H_
