/*
 * hdc2010.h
 *
 *  Created on: 19 août 2020
 *      Author: emiledecosterd
 */

#ifndef HEADERS_03_SENSORS_HDC2010_H_
#define HEADERS_03_SENSORS_HDC2010_H_

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Configures the hdc2010.
 * @details It is supposed that the i2c module is already configured
 */
bool hdc2010_config(void);

/**
 * @brief Reads out the measurements from the hdc2010.
 * @details Reads out the temperature and humidity registers from the hdc2010
 * over the i2c interface. Then computes the temperature and humdity values
 * in deg C and %.
 */
bool hdc2010_read_measurements(void);

/**
 * @brief Reads all the registers of the hdc2010.
 * @details This function can be used during debugging to check that the
 * sensor was correctly configured.
 */
bool hdc2010_read_all_registers(void);

/**
 * @brief Triggers a measurement on the hdc2010.
 * @details This function must be called at least one time to start
 * the measurements, even if hdc2010 is configured in automatic mode.
 */
bool hdc2010_trigger_measurement(void);

/**
 * @brief Getter for the temperature in half-degrees Celsius (divide by 2 for °C).
 */
int16_t hdc2010_get_temperature(void);

/**
 * @brief Getter for the humidity in %
 */
uint32_t hdc2010_get_humditiy(void);

#endif /* HEADERS_03_SENSORS_HDC2010_H_ */
