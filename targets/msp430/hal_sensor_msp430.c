#include "hal_sensor.h"

#include "app_os.h"

#include <msp430.h>
#include "rtc.h"

// ACLK = XT1CLK = 32768 Hz
// Predivider = 1024 => 32 Hz effective clock
// Modulo = 31 => interrupt after 32 ticks = 1s
#define RTC_1S_PREDIVIDER RTC_CLOCKPREDIVIDER_1024
#define RTC_1S_MODULO     31U

float temperature_ = 25.0f;  // Simulated temperature value
uint32_t humidity_ = 50;     // Simulated humidity value

void hal_sensor_init(void)
{
    RTC_init(RTC_BASE, RTC_1S_MODULO, RTC_1S_PREDIVIDER);
}

void hal_sensor_configure(void)
{
    RTC_enableInterrupt(RTC_BASE, RTC_OVERFLOW_INTERRUPT);
    RTC_start(RTC_BASE, RTC_CLOCKSOURCE_XT1CLK);
}

float hal_sensor_get_temperature(void)
{
    temperature_ += 0.1f;  // Simulate a changing temperature
    if (temperature_ > 30.0f)
    {
        temperature_ = 25.0f;  // Reset to initial value
    }
    return temperature_;
}

uint32_t hal_sensor_get_humidity(void)
{
    humidity_ += 1;  // Simulate a changing humidity
    if (humidity_ > 60)
    {
        humidity_ = 50;  // Reset to initial value
    }
    return humidity_;
}

#pragma vector = RTC_VECTOR
__interrupt void RtcIsr(void)
{
    RTC_clearInterrupt(RTC_BASE, RTC_OVERFLOW_INTERRUPT_FLAG);
    app_os_post(EVT_SENSOR_READ_COMPLETE);
    __low_power_mode_off_on_exit();
}
