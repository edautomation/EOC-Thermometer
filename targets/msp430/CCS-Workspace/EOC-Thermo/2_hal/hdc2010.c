#include "hdc2010.h"

#include "bsp.h"
#include "mcal_i2c.h"

/* Register addresses*/
#define HDC2010_REG_TEMP_LSB      (0x0000u)
#define HDC2010_REG_TEMP_MSB      (0x0001u)
#define HDC2010_REG_HUM_LSB       (0x0002u)
#define HDC2010_REG_HUM_MSB       (0x0003u)
#define HDC2010_REG_INT_DRDY      (0x0004u)
#define HDC2010_REG_INT_EN        (0x0007u)
#define HDC2010_REG_CONF_RST_DRDY (0x000Eu)
#define HDC2010_REG_CONF_MEAS     (0x000Fu)
#define HDC2010_REG_MAN_ID_LOW    (0x00FCu)
#define HDC2010_REG_MAN_ID_HIGH   (0x00FDu)
#define HDC2010_REG_DEV_ID_LOW    (0x00FEu)
#define HDC2010_REG_DEV_ID_HIGH   (0x00FFu)

/* Values for output data rate */
#define HDC2010_ODR_ON_DEMAND (0x0000u) /* 000 : No repeated measurements, Trigger on demand */
#define HDC2010_ODR_1_120_HZ  (0x0010u) /* 001 : 1 sample every 2 minutes */
#define HDC2010_ODR_1_60_HZ   (0x0020u) /* 010 : 1 sample every minute */
#define HDC2010_ODR_1_10_HZ   (0x0030u) /* 011 : 1 sample every 10 seconds */
#define HDC2010_ODR_1_5_HZ    (0x0040u) /* 100 : 1 sample every 5 seconds */
#define HDC2010_ODR_1_HZ      (0x0050u) /* 101 : 1 sample every second */
#define HDC2010_ODR_2_HZ      (0x0060u) /* 110 : 2 samples every second */
#define HDC2010_ODR_5_HZ      (0x0070u) /* 111 : 5 samples every second */

/* Interrupt generator */
#define HDC2010_INT_EN_DRDY_EN  (0x0080u) /* 1 : Data ready interrupt generator enable */
#define HDC2010_INT_EN_DRDY_DIS (0x0000u) /* 0 : Data ready interrupt generator disable */

/* Values for interrupt DRDY/INT_EN pin configuration*/
#define HDC2010_DRDY_INTEN_HIGHZ  (0x0000u) /* 0 : high impedance */
#define HDC2010_DRDY_INTEN_ENABLE (0x0004u) /* 1 : enable */

/* Values for soft reset */
#define HDC2010_SOFT_RES  (0x0080u) /* 1 : Soft reset: EEPROM value reload and registers reset */
#define HDC2010_NORMAL_OP (0x0000u) /* 0 : Normal operation mode, this bit is self-clear */

/* Values for temperature measurement resolution */
#define HDC2010_TRES_14BITS (0x0000u) /* 00 : 14 bits resolution */
#define HDC2010_TRES_11BITS (0x0040u) /* 01 : 11 bits resolution */
#define HDC2010_TRES_9BITS  (0x0080u) /* 10 : 9 bits resolution */

/* Values for humidity measurement resolution */
#define HDC2010_HRES_14BITS (0x0000u) /* 00 : 14 bits resolution */
#define HDC2010_HRES_11BITS (0x0010u) /* 01 : 11 bits resolution */
#define HDC2010_HRES_9BITS  (0x0020u) /* 10 : 9 bits resolution */

/* Values for measurement configuration */
#define HDC2010_MEAS_CONF_BOTH (0x0000u) /* 00 : Humidity + temperature */
#define HDC2010_MEAS_CONF_T    (0x0002u) /* 01 : Temperature only */
#define HDC2010_MEAS_CONF_H    (0x0004u) /* 10 : Humidity only */

/* Trigger measurement */
#define HDC2010_TRIGGER_MEAS (0x0001u) /* 1 : Start measurement */

typedef struct
{
    uint16_t temperature_low;
    uint16_t temperature_high;
    uint16_t humidity_low;
    uint16_t humidity_high;
    uint16_t interrupt_dataready;
    uint16_t interrupt_enable;
    uint16_t config_reset_dataready;
    uint16_t config_meas;
    uint16_t manufacturer_id_low;
    uint16_t manufacturer_id_high;
    uint16_t device_id_low;
    uint16_t device_id_high;
} hdc2010_regs_t;

typedef struct
{
    bool valid;
    int16_t temperature;
    uint32_t humidity;
} hdc2010_meas_t;

static hdc2010_regs_t registers_;
static hdc2010_meas_t measurements_;

static bool reset(void);
static bool config_int_mode(void);
static void process_measurements(void);

bool hdc2010_config(void)
{
    /* Local vars */
    bool is_config_successful = true;

    mcal_i2c_init();

    /* Soft reset of sensor, reinit structure */
    is_config_successful = reset();

    /* Sensor needs a little time before it can communicate again. */
    __delay_cycles(32768U);
    is_config_successful = config_int_mode();

    return is_config_successful;
}

bool hdc2010_read_measurements(void)
{
    bool is_read_successful = true;
    uint16_t hdc2010_read_meas[4] = {0, 0, 0, 0};

    is_read_successful = mcal_i2c_read(BSP_SENSOR_I2C_ADDRESS, HDC2010_REG_TEMP_LSB, 4u, hdc2010_read_meas);

    /* Assign read values to registers */
    registers_.temperature_low = hdc2010_read_meas[0];
    registers_.temperature_high = hdc2010_read_meas[1];
    registers_.humidity_low = hdc2010_read_meas[2];
    registers_.humidity_high = hdc2010_read_meas[3];

    process_measurements();

    return is_read_successful;
}

bool hdc2010_read_all_registers(void)
{
    bool is_read_successful = true;
    uint16_t hdc2010_read_all[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    is_read_successful = mcal_i2c_read(BSP_SENSOR_I2C_ADDRESS, HDC2010_REG_TEMP_LSB, 16u, hdc2010_read_all);

    /* Assign read values to registers */
    registers_.temperature_low = hdc2010_read_all[0];
    registers_.temperature_high = hdc2010_read_all[1];
    registers_.humidity_low = hdc2010_read_all[2];
    registers_.humidity_high = hdc2010_read_all[3];
    registers_.interrupt_dataready = hdc2010_read_all[4];
    registers_.interrupt_enable = hdc2010_read_all[7];
    registers_.config_reset_dataready = hdc2010_read_all[14];
    registers_.config_meas = hdc2010_read_all[15];

    return is_read_successful;
}

bool hdc2010_trigger_measurement(void)
{
    bool is_write_successful = true;
    uint16_t hdc2010_trigger_packet[2] = {HDC2010_REG_CONF_MEAS, HDC2010_TRIGGER_MEAS};

    is_write_successful = mcal_i2c_write(BSP_SENSOR_I2C_ADDRESS, 2u, hdc2010_trigger_packet);

    return is_write_successful;
}

int16_t hdc2010_get_temperature(void)
{
    int16_t temp = 0x00FF;

    if (true == measurements_.valid)
    {
        temp = measurements_.temperature;
    }

    return temp;
}

uint32_t hdc2010_get_humditiy(void)
{
    uint16_t hum = 0x00FFu;

    if (true == measurements_.valid)
    {
        hum = measurements_.humidity;
    }

    return (uint32_t)hum;
}

static bool reset(void)
{
    bool is_reset_successful = true;
    uint16_t reset_packet[2] = {0, 0};

    /* Reset structure containing the infos */
    const hdc2010_regs_t hdc2010_init_tmp_regs = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    registers_ = hdc2010_init_tmp_regs;
    measurements_.humidity = 0u;
    measurements_.temperature = 0;
    measurements_.valid = false;

    /* Reset sensor (soft-reset) */
    reset_packet[0] = HDC2010_REG_CONF_RST_DRDY;
    reset_packet[1] = HDC2010_SOFT_RES;
    is_reset_successful = mcal_i2c_write(BSP_SENSOR_I2C_ADDRESS, 2u, reset_packet);

    return is_reset_successful;
}

static bool config_int_mode(void)
{
    /* Local vars */
    bool is_config_successful = true;
    uint16_t int_mode_packet[2] = {0, 0};
    uint16_t int_mode_readback[1] = {0};

    /* Reset and DRDY/INT Configuration register */
    int_mode_packet[0] = HDC2010_REG_CONF_RST_DRDY;
    int_mode_packet[1] = HDC2010_ODR_1_5_HZ + HDC2010_DRDY_INTEN_ENABLE; /* Measure at 1 Hz, enable interrupt pin */
    is_config_successful = mcal_i2c_write(BSP_SENSOR_I2C_ADDRESS, 2u, int_mode_packet);
    is_config_successful = mcal_i2c_read(BSP_SENSOR_I2C_ADDRESS, HDC2010_REG_CONF_RST_DRDY, 1u, int_mode_readback);
    if (int_mode_readback[0] != int_mode_packet[1])
    {
        is_config_successful = false;
    }
    else
    {
        int_mode_readback[0] = 0U;
    }

    /* Interrupt configuration */
    if (true == is_config_successful)
    {
        int_mode_packet[0] = HDC2010_REG_INT_EN;
        int_mode_packet[1] = HDC2010_INT_EN_DRDY_EN; /* Data ready interrupt enable */
        is_config_successful = mcal_i2c_write(BSP_SENSOR_I2C_ADDRESS, 2u, int_mode_packet);
        is_config_successful = mcal_i2c_read(BSP_SENSOR_I2C_ADDRESS, HDC2010_REG_INT_EN, 1u, int_mode_readback);
        if (int_mode_readback[0] != int_mode_packet[1])
        {
            is_config_successful = false;
        }
        else
        {
            int_mode_readback[0] = 0U;
        }
    }
    else
    {
    }

    /* Measurement configuration */
    if (true == is_config_successful)
    {
        int_mode_packet[0] = HDC2010_REG_CONF_MEAS;
        int_mode_packet[1] = (HDC2010_TRES_9BITS + HDC2010_HRES_9BITS + HDC2010_MEAS_CONF_BOTH); /* Measure both hum and temp, resolution 9 bits*/
        is_config_successful = mcal_i2c_write(BSP_SENSOR_I2C_ADDRESS, 2u, int_mode_packet);
        is_config_successful = mcal_i2c_read(BSP_SENSOR_I2C_ADDRESS, HDC2010_REG_CONF_MEAS, 1u, int_mode_readback);
        if (int_mode_readback[0] != int_mode_packet[1])
        {
            is_config_successful = false;
        }
        else
        {
        }
    }
    else
    {
    }

    return is_config_successful;
}

static void process_measurements(void)
{
    /* Local variables */
    uint32_t temperature_u32;
    uint16_t temperature_u16;
    uint32_t humidity_u32;
    uint32_t humidity_u16;

    /* Assemble the two 8 bit register values into a 16 bit value and then 32 bits for further calculations */
    temperature_u16 = ((registers_.temperature_high << 8) | registers_.temperature_low);
    temperature_u32 = (uint32_t)temperature_u16;
    humidity_u16 = ((registers_.humidity_high << 8) | registers_.humidity_low);
    humidity_u32 = (uint32_t)humidity_u16;

    /* Compute temperature and humidity */
    temperature_u32 = ((temperature_u32 * 165uL) >> 15);
    measurements_.temperature = (int16_t)((int32_t)temperature_u32 - (int32_t)80);
    measurements_.humidity = ((humidity_u32 * 100uL) >> 16);
    measurements_.valid = true;
}
