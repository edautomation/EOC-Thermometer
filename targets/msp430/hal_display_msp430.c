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

void hal_display_show_temperature(float temp)
{
    // Sanity check
    if ((temp < -999.9f) || (temp > 999.9f))
    {
        return;
    }

    clearLCD();

    // Units
    showChar('C', pos6);

    // Handle negative values
    if (temp < 0.0f)
    {
        temp *= (-1);
        // Negative sign
        LCDMEM[pos1 + 1] |= 0x04;
    }

    int16_t temp_int = (int16_t)temp;
    int16_t temp_dec = ((int16_t)(temp * 10.0) % 10);
    if (temp_int >= 100)
    {
        int16_t hundreds = temp_int / 100;
        temp_int -= (hundreds * 100);
        showChar(hundreds + '0', pos2);
    }
    if (temp_int >= 10)
    {
        int16_t tens = temp_int / 10;
        temp_int -= (tens * 10);
        showChar(tens + '0', pos3);
    }
    if (temp_int >= 1)
    {
        showChar(temp_int + '0', pos4);
    }
    showChar(temp_dec + '0', pos5);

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
    if (humidity >= 1)
    {
        showChar(humidity + '0', pos4);
    }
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
