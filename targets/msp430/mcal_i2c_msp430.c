#include "mcal_i2c.h"

#include "bsp.h"

#include "msp430fr4133.h"

#include <stddef.h>

enum i2c_error_t
{
    I2C_ERR_NONE = 0,
    I2C_ERR_NACK,
    I2C_ERR_UNKOWN
};

struct i2c_transfer_t
{
    uint16_t slave_addr;
    uint16_t byte_cnt;
    uint16_t buf_len;
    const uint16_t* tx_buf;
    uint16_t* rx_buf;
    enum i2c_error_t err;
};

static struct i2c_transfer_t transfer_;

static void i2c_start_transmit(void);
static void i2c_start_receive(void);

__interrupt void i2c_isr(void);  // For MISRA 8.1

void mcal_i2c_init(void)
{
    // Init helper structure
    transfer_.slave_addr = 0;
    transfer_.byte_cnt = 0;
    transfer_.buf_len = 0;
    transfer_.tx_buf = NULL;
    transfer_.rx_buf = NULL;
    transfer_.err = I2C_ERR_NONE;

    // Put eUSCI_B in reset state
    UCB0CTLW0 |= UCSWRST;

    // I2C master mode
    UCB0CTLW0 |= UCMST + UCMODE_3 + UCSYNC + UCSSEL_2;

    // Automatic STOP assertion
    UCB0CTLW1 = UCASTP_2;

    // Bit rate
    UCB0BRW = 0x08;

    // Configure I2C pins (device specific)
    BSP_I2C_SDA_DIR &= ~(BSP_I2C_SDA_BIT);
    BSP_I2C_SCL_DIR &= ~(BSP_I2C_SCL_BIT);
    BSP_I2C_SDA_SEL0 |= BSP_I2C_SDA_BIT;
    BSP_I2C_SDA_SEL0 |= BSP_I2C_SCL_BIT;

    // eUSCI_B in operational state
    UCB0CTLW0 &= ~UCSWRST;
}

bool mcal_i2c_write(uint16_t slave_address,
                    uint16_t buffer_length,
                    const uint16_t* p_data)
{
    bool retval = true;

    // Write parameters to module global variable
    transfer_.slave_addr = slave_address;
    transfer_.buf_len = buffer_length;
    transfer_.tx_buf = p_data;
    transfer_.byte_cnt = 0;

    // Initiate transaction
    i2c_start_transmit();

    // CPU to sleep, waiting for interrupt to return to active mode
    __bis_SR_register(LPM0_bits);

    if (I2C_ERR_NONE != transfer_.err)
    {
        retval = false;
    }
    else
    {
    }

    return (retval);
}

bool mcal_i2c_read(uint16_t slave_address,
                   uint16_t register_address,
                   uint16_t buffer_length,
                   uint16_t* p_data)
{
    bool retval = true;
    const uint16_t addr_buf[1] = {register_address};

    // Transmit address to be read to the sensor
    retval = mcal_i2c_write(slave_address, 1, addr_buf);

    if (true == retval)
    {
        // Write parameters to module global variable
        transfer_.slave_addr = slave_address;
        transfer_.buf_len = buffer_length;
        transfer_.rx_buf = p_data;
        transfer_.byte_cnt = 0;

        // Initiate transaction
        i2c_start_receive();

        // CPU to sleep, waiting for interrupt to return to active mode
        __bis_SR_register(LPM0_bits);

        if (I2C_ERR_NONE != transfer_.err)
        {
            retval = false;
        }
        else
        {
        }
    }
    else
    {
    }

    return (retval);
}

static void i2c_start_transmit(void)
{
    // Wait for bus to be available
    while (UCB0STATW & UCBBUSY)
    {
    };

    // Put eUSCI_B in reset state
    UCB0CTLW0 |= UCSWRST;

    // Transmit mode
    UCB0CTLW0 |= UCTR;

    // TX n bytes of data
    UCB0TBCNT = transfer_.buf_len;

    // Slave address
    UCB0I2CSA = transfer_.slave_addr;

    // eUSCI_B in operational state
    UCB0CTLW0 &= ~UCSWRST;

    // Enable TX-interrupt, not acknowledged and byte counter
    UCB0IE |= UCTXIE + UCNACKIE + UCBCNTIE;
    UCB0IE &= ~UCRXIE;

    // Generate start condition
    UCB0CTLW0 |= UCTXSTT;
}

static void i2c_start_receive(void)
{
    // Wait for bus to be available
    while (UCB0STATW & UCBBUSY)
    {
    };

    // Put eUSCI_B in reset state
    UCB0CTLW0 |= UCSWRST;

    // Receive mode
    UCB0CTLW0 &= ~UCTR;

    // TX n bytes of data
    UCB0TBCNT = transfer_.buf_len;

    // Slave address
    UCB0I2CSA = transfer_.slave_addr;

    // eUSCI_B in operational state
    UCB0CTLW0 &= ~UCSWRST;

    // Enable RX-interrupt, not acknowledged and byte counter
    UCB0IE |= UCRXIE + UCNACKIE + UCBCNTIE;
    UCB0IE &= ~UCTXIE;

    // Generate start condition
    UCB0CTLW0 |= UCTXSTT;
}

#pragma vector = USCI_B0_VECTOR
__interrupt void i2c_isr(void)
{
    switch (__even_in_range(UCB0IV, 0x1e))
    {
        case 0x04:  // Vector 4: NACKIFG
            transfer_.err = I2C_ERR_NACK;
            UCB0CTLW0 |= UCTXSTP;
            break;
        case 0x16:  // Vector 22: RXIFG0
            transfer_.rx_buf[transfer_.byte_cnt] = (UCB0RXBUF & 0x00FF);
            transfer_.byte_cnt++;
            break;
        case 0x18:  // Vector 24: TXIFG0
            UCB0TXBUF = (transfer_.tx_buf[transfer_.byte_cnt] & 0x00FF);
            transfer_.byte_cnt++;
            break;
        case 0x1a:  // Byte counter is zero
            __low_power_mode_off_on_exit();
            break;
        default:
            break;
    }
}
