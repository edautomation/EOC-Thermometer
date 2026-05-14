#include "app_os.h"

#include "app_event_queue.h"
#include "global_defs.h"
#include "hal_mcu.h"

#include <stddef.h>

extern void (*g_init_funcs[])(void);
extern void (*g_dispatch_funcs[])(enum event_t event);

static bool get_event(uint8_t* const event)
{
    bool is_event = false;
    if (!app_event_queue_is_empty())
    {
        app_event_queue_pop(event);
        is_event = true;
    }
    return is_event;
}

void app_os_init(void)
{
    uint16_t i = 0;

    // Watchdog needed in case any init function hangs
    hal_mcu_wdg_init();
    hal_mcu_wdg_start();

    hal_mcu_enable_interrupts();

    // Last function pointer in the list MUST be null!!
    while (g_init_funcs[i] != NULL)
    {
        g_init_funcs[i]();
        i++;
    }
}

void app_os_run(void)
{
    // Disable interrupts to cover the case where an interrupt writes a new event after we checked
    // if there was any event. Otherwise we might sleep although there is an event to process.
    // See https://www.state-machine.com/doc/Samek0710.pdf
    hal_mcu_disable_interrupts();

    // Check idle condition: no event in queue
    uint8_t event = 0;
    bool is_event = get_event(&event);
    if (!is_event)
    {
        // Watchdog not stopped because measurements showed it's consumption is not relevant.
        // Watchdog timeout must be set to a longer value than the max expected sleep time.

        hal_mcu_sleep();  // This enables interrupts
    }
    else
    {
        hal_mcu_enable_interrupts();

        uint16_t i = 0;
        while (g_dispatch_funcs[i] != NULL)
        {
            g_dispatch_funcs[i]((enum event_t)event);
            hal_mcu_wdg_service();
            i++;
        }
    }
}

void app_os_post(enum event_t event)
{
    ASSERT(event < UINT8_MAX);
    app_event_queue_push((uint8_t)event);
}

void app_os_deinit(void)
{
    hal_mcu_disable_interrupts();
    hal_mcu_wdg_stop();
    hal_mcu_sleep_deep();
}
