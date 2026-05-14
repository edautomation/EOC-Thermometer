#include "hal_sensor.h"

#include "app_os.h"

#include "bsp.h"
#include "hdc2010.h"
#include "mcal_dio.h"

int16_t temperature_x2_ = 25;
uint32_t humidity_ = 50;        // Simulated humidity value

static bool is_sensor_read_ = false;

static void sensor_int_cb(void)
{
    mcal_dio_interrupt_disable(BSP_SENSOR_INT_PORT, BSP_SENSOR_INT_BIT);

    is_sensor_read_ = false;
    app_os_post(EVT_SENSOR_READ_COMPLETE);
}

static void read_sensor(void)
{
    bool is_read_successful = hdc2010_read_measurements();
    if (!is_read_successful)
    {
        app_os_post(EVT_ERROR);
    }
    else
    {
        is_sensor_read_ = true;
        temperature_x2_ = hdc2010_get_temperature();
        humidity_ = hdc2010_get_humditiy();
    }

    mcal_dio_interrupt_enable(BSP_SENSOR_INT_PORT, BSP_SENSOR_INT_BIT,
                              MCAL_DIO_INT_EDGE_FALLING, sensor_int_cb);
}

void hal_sensor_init(void)
{
    mcal_dio_configure_input(BSP_SENSOR_INT_PORT, BSP_SENSOR_INT_BIT,
                             MCAL_DIO_ACTIVE_LOW, MCAL_DIO_PULL_UP);
}

void hal_sensor_configure(void)
{
    // Maximum 3 tries to configure sensor before error
    bool config_dig_sensor_success = true;
    uint16_t config_dig_sensor_tries = 3u;

    // Configure Temperature and humidity sensor
    do
    {
        config_dig_sensor_tries--;
        config_dig_sensor_success = hdc2010_config();
    } while ((false == config_dig_sensor_success) && (0u < config_dig_sensor_tries));

    // Configuration of digital sensor impossible
    if (false == config_dig_sensor_success)
    {
        app_os_post(EVT_ERROR);
    }
    else
    {
        mcal_dio_interrupt_enable(BSP_SENSOR_INT_PORT, BSP_SENSOR_INT_BIT,
                                  MCAL_DIO_INT_EDGE_FALLING, sensor_int_cb);
        hdc2010_trigger_measurement();
    }
}

int16_t hal_sensor_get_temperature(void)
{
    if (!is_sensor_read_)
    {
        read_sensor();
    }

    return temperature_x2_;
}

uint32_t hal_sensor_get_humidity(void)
{
    if (!is_sensor_read_)
    {
        read_sensor();
    }

    return humidity_;
}
