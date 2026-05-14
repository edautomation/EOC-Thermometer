#include "mocks.hpp"

extern "C" {
#include "app_controller.h"
}

#include <gtest/gtest.h>

class ControllerTest : public ::testing::Test
{
  protected:
    void SetUp() override
    {
        ResetMocks();
        drive_to_temperature();
    }

    void drive_to_temperature()
    {
        app_controller_init();                   // resets FSM to state_init, calls state_init_enter
        app_controller_dispatch(EVT_INIT_DONE);  // transitions to state_temperature
        ResetMocks();                            // clear call counts from the setup sequence
    }

    void drive_to_humidity()
    {
        drive_to_temperature();
        app_controller_dispatch(EVT_BUTTON_SHORT_PRESS);  // transitions to state_humidity
        ResetMocks();
    }

    void drive_to_error()
    {
        drive_to_temperature();
        hal_sensor_get_temperature_fake.return_val = 400;  // invalid (> 200 half-degrees = 100°C)
        app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
        app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
        app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
        app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);  // cnt > 3 → posts EVT_ERROR
        app_controller_dispatch(EVT_ERROR);                 // transitions to state_error
        ResetMocks();
    }
};

TEST_F(ControllerTest, NormalCycle_TempToHumidityToTemp)
{
    // state_temperature -> state_humidity via short press
    hal_sensor_get_humidity_fake.return_val = 65u;
    app_controller_dispatch(EVT_BUTTON_SHORT_PRESS);
    EXPECT_GE(hal_display_show_humidity_fake.call_count, 1u);
    EXPECT_EQ(hal_display_show_humidity_fake.arg0_val, 65u);

    // state_humidity -> state_temperature via short press
    hal_sensor_get_temperature_fake.return_val = 45;  // 22.5°C in half-degrees
    app_controller_dispatch(EVT_BUTTON_SHORT_PRESS);
    EXPECT_GE(hal_display_show_temperature_fake.call_count, 1u);
    EXPECT_EQ(hal_display_show_temperature_fake.arg0_val, 45);
}

TEST_F(ControllerTest, Temperature_ToError_OnSensorFail)
{
    // 4 consecutive invalid temperature readings post EVT_ERROR (cnt > 3)
    hal_sensor_get_temperature_fake.return_val = 400;  // invalid (> 200 half-degrees = 100°C)

    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    EXPECT_EQ(app_os_post_fake.call_count, 0u);

    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    EXPECT_EQ(app_os_post_fake.call_count, 1u);
    EXPECT_EQ(app_os_post_fake.arg0_val, EVT_ERROR);

    // Dispatch the posted error to trigger the transition to state_error
    app_controller_dispatch(EVT_ERROR);
    EXPECT_EQ(hal_display_show_error_fake.call_count, 1u);
}

TEST_F(ControllerTest, Humidity_ToError_OnSensorFail)
{
    drive_to_humidity();

    // 4 consecutive invalid humidity readings post EVT_ERROR (cnt > 3)
    hal_sensor_get_humidity_fake.return_val = 200u;  // invalid (> 100)

    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    EXPECT_EQ(app_os_post_fake.call_count, 0u);

    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    EXPECT_EQ(app_os_post_fake.call_count, 1u);
    EXPECT_EQ(app_os_post_fake.arg0_val, EVT_ERROR);

    // Dispatch the posted error to trigger the transition to state_error
    app_controller_dispatch(EVT_ERROR);
    EXPECT_EQ(hal_display_show_error_fake.call_count, 1u);
}

TEST_F(ControllerTest, Error_Recovery_ToTemperature)
{
    drive_to_error();

    // Valid temperature reading in state_error posts EVT_RECOVERED
    hal_sensor_get_temperature_fake.return_val = 50;  // 25°C in half-degrees, valid
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    EXPECT_EQ(app_os_post_fake.call_count, 1u);
    EXPECT_EQ(app_os_post_fake.arg0_val, EVT_RECOVERED);

    // Dispatch EVT_RECOVERED transitions back to state_temperature
    app_controller_dispatch(EVT_RECOVERED);
    EXPECT_GE(hal_display_show_temperature_fake.call_count, 1u);
}

TEST_F(ControllerTest, Temperature_ValidSensorRead_ShowsTemperature)
{
    hal_sensor_get_temperature_fake.return_val = 50;  // 25°C in half-degrees, valid
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    EXPECT_GE(hal_display_show_temperature_fake.call_count, 1u);
    EXPECT_EQ(hal_display_show_temperature_fake.arg0_val, 50);
    EXPECT_EQ(app_os_post_fake.call_count, 0u);
}

TEST_F(ControllerTest, Humidity_ValidSensorRead_ShowsHumidity)
{
    drive_to_humidity();

    hal_sensor_get_humidity_fake.return_val = 50u;  // valid (<= 100)
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    EXPECT_GE(hal_display_show_humidity_fake.call_count, 1u);
    EXPECT_EQ(hal_display_show_humidity_fake.arg0_val, 50u);
    EXPECT_EQ(app_os_post_fake.call_count, 0u);
}

TEST_F(ControllerTest, Error_InvalidSensorRead_NoRecovery)
{
    drive_to_error();

    hal_sensor_get_temperature_fake.return_val = 400;  // invalid (> 200 half-degrees = 100°C)
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    EXPECT_EQ(app_os_post_fake.call_count, 0u);
}

TEST_F(ControllerTest, Temperature_CntResetsOnReentry)
{
    // Accumulate 3 invalid reads (cnt = 3, not yet > 3)
    hal_sensor_get_temperature_fake.return_val = 200.0f;
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);

    // Transition away and back — entry action resets cnt to 0
    app_controller_dispatch(EVT_BUTTON_SHORT_PRESS);  // → state_humidity
    app_controller_dispatch(EVT_BUTTON_SHORT_PRESS);  // → state_temperature (cnt = 0)
    ResetMocks();

    // A fresh 4 invalids are now required to trigger EVT_ERROR
    hal_sensor_get_temperature_fake.return_val = 400;  // invalid (> 200 half-degrees = 100°C)
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    EXPECT_EQ(app_os_post_fake.call_count, 0u);

    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    EXPECT_EQ(app_os_post_fake.call_count, 1u);
    EXPECT_EQ(app_os_post_fake.arg0_val, EVT_ERROR);
}

TEST_F(ControllerTest, Humidity_CntResetsOnReentry)
{
    drive_to_humidity();

    // Accumulate 3 invalid reads (cnt = 3, not yet > 3)
    hal_sensor_get_humidity_fake.return_val = 200u;
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);

    // Transition away and back — entry action resets cnt to 0
    app_controller_dispatch(EVT_BUTTON_SHORT_PRESS);  // → state_temperature
    app_controller_dispatch(EVT_BUTTON_SHORT_PRESS);  // → state_humidity (cnt = 0)
    ResetMocks();

    // A fresh 4 invalids are now required to trigger EVT_ERROR
    hal_sensor_get_humidity_fake.return_val = 200u;  // invalid (> 100)
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    EXPECT_EQ(app_os_post_fake.call_count, 0u);

    app_controller_dispatch(EVT_SENSOR_READ_COMPLETE);
    EXPECT_EQ(app_os_post_fake.call_count, 1u);
    EXPECT_EQ(app_os_post_fake.arg0_val, EVT_ERROR);
}
