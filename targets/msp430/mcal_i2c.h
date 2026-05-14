#ifndef MCAL_I2C_H_
#define MCAL_I2C_H_

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Initializes the I2C peripheral in master mode.
 */
void mcal_i2c_init(void);

/**
 * @brief Writes data to an I2C slave.
 * @param slave_address 7-bit address of the I2C slave.
 * @param buffer_length Number of bytes to write.
 * @param p_data Pointer to the data buffer to be written.
 * @return true on success, false if a NACK or error occurred.
 */
bool mcal_i2c_write(uint16_t slave_address,
                    uint16_t buffer_length,
                    const uint16_t* p_data);

/**
 * @brief Reads data from an I2C slave.
 * @param slave_address 7-bit address of the I2C slave.
 * @param register_address Address of the first register to read.
 * @param buffer_length Number of bytes to read.
 * @param p_data Pointer to the buffer that will receive the data.
 * @return true on success, false if a NACK or error occurred.
 */
bool mcal_i2c_read(uint16_t slave_address,
                   uint16_t register_address,
                   uint16_t buffer_length,
                   uint16_t* p_data);

#endif  /* MCAL_I2C_H_ */
