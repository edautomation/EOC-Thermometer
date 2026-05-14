/**
 * @file hal_display.h
 * @brief Hardware Abstraction Layer for the display peripheral.
 *
 * Provides an interface for initializing the display and rendering
 * predefined screens such as a splash screen and sensor readings.
 */

#ifndef HAL_DISPLAY_H_
#define HAL_DISPLAY_H_

#include <stdint.h>

/**
 * @brief Initialize the display hardware.
 *
 * Must be called once before any other hal_display function.
 * Sets up the display controller and clears the screen.
 */
void hal_display_init(void);

/**
 * @brief Show the splash screen.
 *
 * Renders a startup/welcome screen. Typically called once after
 * initialization, before transitioning to normal operation.
 */
void hal_display_show_splash(void);

/**
 * @brief Display a temperature reading.
 *
 * Renders the given temperature value on the display.
 *
 * @param temperature_x2 Temperature in half-degrees Celsius (e.g. 50 = 25.0°C, 49 = 24.5°C).
 */
void hal_display_show_temperature(int16_t temperature_x2);

/**
 * @brief Display a humidity reading.
 *
 * Renders the given relative humidity value on the display.
 *
 * @param humidity Relative humidity in percent (0–100).
 */
void hal_display_show_humidity(uint32_t humidity);

/**
 * @brief Display the error screen ("----").
 *
 * Renders a fixed error indication on the display, used when the sensor
 * has produced too many consecutive invalid readings.
 */
void hal_display_show_error(void);

#endif  // HAL_DISPLAY_H_
