#include "hal_display.h"

#include "hal_LCD.h"

void hal_display_init(void)
{
    Init_LCD();
    clearLCD();
}

void hal_display_show_splash(void)
{
    clearLCD();
    showChar('8', pos1);
    showChar('8', pos2);
    showChar('8', pos3);
    showChar('8', pos4);
    showChar('8', pos5);
    showChar('8', pos6);
}

void hal_display_show_temperature(int16_t temp_x2)
{
    // Sanity check
    if ((temp_x2 < -1999) || (temp_x2 > 1999))
    {
        return;
    }

    clearLCD();

    // Units
    showChar('C', pos6);

    // Handle negative values
    if (temp_x2 < 0)
    {
        temp_x2 = (int16_t)(-temp_x2);
        // Negative sign
        LCDMEM[pos1 + 1] |= 0x04;
    }

    int16_t int_part = temp_x2 >> 1;
    int16_t tenths = (temp_x2 & 1) ? 5 : 0;

    if (int_part >= 100)
    {
        int16_t hundreds = int_part / 100;
        int_part -= (hundreds * 100);
        showChar(hundreds + '0', pos2);
    }
    if (int_part >= 10)
    {
        int16_t tens = int_part / 10;
        int_part -= (tens * 10);
        showChar(tens + '0', pos3);
    }
    if (int_part >= 1)
    {
        showChar(int_part + '0', pos4);
    }
    if (int_part == 0)
    {
        showChar('0', pos4);
    }
    showChar(tenths + '0', pos5);

    // Decimal point
    LCDMEM[pos4 + 1] |= 0x01;

    // Degree symbol
    LCDMEM[pos5 + 1] |= 0x04;
}

void hal_display_show_humidity(uint32_t humidity)
{
    // Sanity check
    if (humidity > 99u)
    {
        return;
    }

    clearLCD();

    // Units
    showChar('R', pos5);
    showChar('H', pos6);

    if (humidity >= 10)
    {
        int16_t tens = humidity / 10;
        humidity -= (tens * 10);
        showChar(tens + '0', pos3);
    }
    showChar(humidity + '0', pos4);
}

void hal_display_show_error(void)
{
    clearLCD();
    showChar('E', pos2);
    showChar('R', pos3);
    showChar('R', pos4);
    showChar('O', pos5);
    showChar('R', pos6);
}
