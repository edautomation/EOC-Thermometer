#include "app_controller.h"
#include "app_os.h"

#include "hal_button.h"
#include "hal_display.h"
#include "hal_mcu.h"
#include "hal_sensor.h"

#include <stddef.h>

void (*g_init_funcs[])(void) = {
    hal_button_init,
    hal_display_init,
    hal_sensor_init,
    app_controller_init,
    NULL,
};

void (*g_dispatch_funcs[])(enum event_t event) = {
    app_controller_dispatch,
    NULL,
};

void main(void)
{
    hal_mcu_init_clocks();

    app_os_init();

    while (1)
    {
        app_os_run();
    }
}
