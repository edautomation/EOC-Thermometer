#include "app_controller.h"

#include "app_fsm.h"

#include "hal_button.h"
#include "hal_display.h"
#include "hal_sensor.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* =========================================================================
 * PRIVATE FUNCTIONS
 * ========================================================================= */

/* =========================================================================
 * FORWARD DECLARATIONS
 * ========================================================================= */

static void state_init_enter(void);
static const struct state_t* state_init_process(enum event_t event);

static void state_temperature_enter(void);
static const struct state_t* state_temperature_process(enum event_t event);

static void state_humidity_enter(void);
static const struct state_t* state_humidity_process(enum event_t event);

/* =========================================================================
 * STATIC VARIABLES
 * ========================================================================= */

static const struct state_t state_init = {
    .enter = state_init_enter,
    .process = state_init_process,
    .exit = NULL,
};

static const struct state_t state_temperature = {
    .enter = state_temperature_enter,
    .process = state_temperature_process,
    .exit = NULL,
};

static const struct state_t state_humidity = {
    .enter = state_humidity_enter,
    .process = state_humidity_process,
    .exit = NULL,
};

static struct state_machine_t fsm = {
    .actual_state = &state_init,
};

/* =========================================================================
 * PUBLIC FUNCTIONS
 * ========================================================================= */

void app_controller_init(void)
{
    fsm.actual_state = &state_init;
    app_fsm_start(&fsm);
}

void app_controller_dispatch(enum event_t event)
{
    app_fsm_dispatch(&fsm, event);
}

/* =========================================================================
 * STATE: INIT
 * ========================================================================= */

static void state_init_enter(void)
{
    hal_display_show_splash();
    hal_sensor_configure();
    app_os_post(EVT_INIT_DONE);
}

static const struct state_t* state_init_process(enum event_t event)
{
    if (EVT_INIT_DONE == event)
    {
        return &state_temperature;
    }

    return NULL;
}

/* =========================================================================
 * STATE: TEMPERATURE
 * ========================================================================= */

static void state_temperature_enter(void)
{
    float temperature = hal_sensor_get_temperature();
    hal_display_show_temperature(temperature);
}

static const struct state_t* state_temperature_process(enum event_t event)
{
    const struct state_t* next_state = NULL;
    if (EVT_SENSOR_READ_COMPLETE == event)
    {
        float temperature = hal_sensor_get_temperature();
        hal_display_show_temperature(temperature);
    }
    else if (EVT_BUTTON_SHORT_PRESS == event)
    {
        next_state = &state_humidity;
    }
    else
    {
        // Event not handled
    }

    return next_state;
}

/* =========================================================================
 * STATE: HUMIDITY
 * ========================================================================= */

static void state_humidity_enter(void)
{
    uint32_t humidity = hal_sensor_get_humidity();
    hal_display_show_humidity(humidity);
}

static const struct state_t* state_humidity_process(enum event_t event)
{
    const struct state_t* next_state = NULL;
    if (EVT_SENSOR_READ_COMPLETE == event)
    {
        uint32_t humidity = hal_sensor_get_humidity();
        hal_display_show_humidity(humidity);
    }
    else if (EVT_BUTTON_SHORT_PRESS == event)
    {
        next_state = &state_temperature;
    }
    else
    {
        // Event not handled
    }
    return next_state;
}
