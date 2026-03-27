#ifndef HAL_SENSOR_H_
#define HAL_SENSOR_H_

#include <stdint.h>

/**
 * @brief Initialize the sensor hardware.
 *
 * Configures the sensor peripheral and its interrupt. Must be called
 * before any other hal_sensor function. The sensor handles measurements
 * autonomously; when a new measurement is available, the interrupt handler
 * posts the appropriate event to notify the application.
 */
void hal_sensor_init(void);

/**
 * @brief Configure the sensor measurement parameters.
 *
 * Sets the sensor's measurement settings such as resolution and rate.
 */
void hal_sensor_configure(void);

/**
 * @brief Get the last measured temperature.
 *
 * Returns the temperature value from the most recent completed measurement.
 *
 * @return Temperature in degrees Celsius.
 */
float hal_sensor_get_temperature(void);

/**
 * @brief Get the last measured humidity.
 *
 * Returns the humidity value from the most recent completed measurement.
 *
 * @return Relative humidity in percent (0–100).
 */
uint32_t hal_sensor_get_humidity(void);

#endif  // HAL_SENSOR_H_
