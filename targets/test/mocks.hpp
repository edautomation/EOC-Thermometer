#ifndef MOCKS_HPP_
#define MOCKS_HPP_

extern "C" {
#include "app_os.h"
#include "hal_button.h"
#include "hal_display.h"
#include "hal_mcu.h"
#include "hal_sensor.h"
}

#include "fff.h"

DECLARE_FAKE_VOID_FUNC(ENTER_CRITICAL_SECTION);
DECLARE_FAKE_VOID_FUNC(EXIT_CRITICAL_SECTION);

DECLARE_FAKE_VOID_FUNC(hal_mcu_init_clocks);
DECLARE_FAKE_VOID_FUNC(hal_mcu_enable_interrupts);
DECLARE_FAKE_VOID_FUNC(hal_mcu_disable_interrupts);

DECLARE_FAKE_VOID_FUNC(hal_mcu_wdg_init);
DECLARE_FAKE_VOID_FUNC(hal_mcu_wdg_start);
DECLARE_FAKE_VOID_FUNC(hal_mcu_wdg_stop);
DECLARE_FAKE_VOID_FUNC(hal_mcu_wdg_service);

DECLARE_FAKE_VOID_FUNC(hal_mcu_doze);
DECLARE_FAKE_VOID_FUNC(hal_mcu_sleep);
DECLARE_FAKE_VOID_FUNC(hal_mcu_sleep_deep);

DECLARE_FAKE_VOID_FUNC(hal_sensor_init);
DECLARE_FAKE_VOID_FUNC(hal_sensor_configure);
DECLARE_FAKE_VALUE_FUNC(int16_t, hal_sensor_get_temperature);
DECLARE_FAKE_VALUE_FUNC(uint32_t, hal_sensor_get_humidity);

DECLARE_FAKE_VOID_FUNC(hal_display_init);
DECLARE_FAKE_VOID_FUNC(hal_display_show_splash);
DECLARE_FAKE_VOID_FUNC(hal_display_show_temperature, int16_t);
DECLARE_FAKE_VOID_FUNC(hal_display_show_humidity, uint32_t);
DECLARE_FAKE_VOID_FUNC(hal_display_show_error);

DECLARE_FAKE_VOID_FUNC(hal_button_init);

DECLARE_FAKE_VOID_FUNC(app_os_init);
DECLARE_FAKE_VOID_FUNC(app_os_run);
DECLARE_FAKE_VOID_FUNC(app_os_post, enum event_t);
DECLARE_FAKE_VOID_FUNC(app_os_deinit);

void ResetMocks();

#endif  // MOCKS_HPP_
