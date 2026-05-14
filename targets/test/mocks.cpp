#include "mocks.hpp"

DEFINE_FFF_GLOBALS;

DEFINE_FAKE_VOID_FUNC(ENTER_CRITICAL_SECTION);
DEFINE_FAKE_VOID_FUNC(EXIT_CRITICAL_SECTION);

DEFINE_FAKE_VOID_FUNC(hal_mcu_init_clocks);
DEFINE_FAKE_VOID_FUNC(hal_mcu_enable_interrupts);
DEFINE_FAKE_VOID_FUNC(hal_mcu_disable_interrupts);

DEFINE_FAKE_VOID_FUNC(hal_mcu_wdg_init);
DEFINE_FAKE_VOID_FUNC(hal_mcu_wdg_start);
DEFINE_FAKE_VOID_FUNC(hal_mcu_wdg_stop);
DEFINE_FAKE_VOID_FUNC(hal_mcu_wdg_service);

DEFINE_FAKE_VOID_FUNC(hal_mcu_doze);
DEFINE_FAKE_VOID_FUNC(hal_mcu_sleep);
DEFINE_FAKE_VOID_FUNC(hal_mcu_sleep_deep);

DEFINE_FAKE_VOID_FUNC(hal_sensor_init);
DEFINE_FAKE_VOID_FUNC(hal_sensor_configure);
DEFINE_FAKE_VALUE_FUNC(int16_t, hal_sensor_get_temperature);
DEFINE_FAKE_VALUE_FUNC(uint32_t, hal_sensor_get_humidity);

DEFINE_FAKE_VOID_FUNC(hal_display_init);
DEFINE_FAKE_VOID_FUNC(hal_display_show_splash);
DEFINE_FAKE_VOID_FUNC(hal_display_show_temperature, int16_t);
DEFINE_FAKE_VOID_FUNC(hal_display_show_humidity, uint32_t);
DEFINE_FAKE_VOID_FUNC(hal_display_show_error);

DEFINE_FAKE_VOID_FUNC(hal_button_init);

DEFINE_FAKE_VOID_FUNC(app_os_init);
DEFINE_FAKE_VOID_FUNC(app_os_run);
DEFINE_FAKE_VOID_FUNC(app_os_post, enum event_t);
DEFINE_FAKE_VOID_FUNC(app_os_deinit);

void ResetMocks()
{
    RESET_FAKE(ENTER_CRITICAL_SECTION);
    RESET_FAKE(EXIT_CRITICAL_SECTION);

    RESET_FAKE(hal_mcu_init_clocks);
    RESET_FAKE(hal_mcu_enable_interrupts);
    RESET_FAKE(hal_mcu_disable_interrupts);

    RESET_FAKE(hal_mcu_wdg_init);
    RESET_FAKE(hal_mcu_wdg_start);
    RESET_FAKE(hal_mcu_wdg_stop);
    RESET_FAKE(hal_mcu_wdg_service);

    RESET_FAKE(hal_mcu_doze);
    RESET_FAKE(hal_mcu_sleep);
    RESET_FAKE(hal_mcu_sleep_deep);

    RESET_FAKE(hal_sensor_init);
    RESET_FAKE(hal_sensor_configure);
    RESET_FAKE(hal_sensor_get_temperature);
    RESET_FAKE(hal_sensor_get_humidity);

    RESET_FAKE(hal_display_init);
    RESET_FAKE(hal_display_show_splash);
    RESET_FAKE(hal_display_show_temperature);
    RESET_FAKE(hal_display_show_humidity);
    RESET_FAKE(hal_display_show_error);

    RESET_FAKE(hal_button_init);

    RESET_FAKE(app_os_init);
    RESET_FAKE(app_os_run);
    RESET_FAKE(app_os_post);
    RESET_FAKE(app_os_deinit);
}
