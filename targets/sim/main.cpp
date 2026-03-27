#include <atomic>
#include <csignal>
#include <iostream>

extern "C" {
#include "global_defs.h"

#include "app_controller.h"
#include "app_os.h"

#include "hal_button.h"
#include "hal_display.h"
#include "hal_sensor.h"
}

#include "etl/array.h"

namespace
{
std::atomic<bool> running_{true};

void SignalHandler(int signal)
{
    if (signal == SIGINT)
    {
        running_.store(false);
    }
}

}  // namespace

int main(int argc, char* argv[])
{
    (void)argc;
    (void)argv;

    std::signal(SIGINT, SignalHandler);

    app_os_init();

    while (running_.load())
    {
        app_os_run();
    }

    app_os_deinit();

    return 0;
}

// Global variables definition
extern "C" void (*g_init_funcs[])(void) =
    {
        hal_display_init,
        hal_sensor_init,
        hal_button_init,
        app_controller_init,
        NULL  // Must be last element
};
extern "C" void (*g_dispatch_funcs[])(enum event_t event) =
    {
        app_controller_dispatch,
        NULL  // Must be last element
};
