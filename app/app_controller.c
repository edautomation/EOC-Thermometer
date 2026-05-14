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

static bool is_temperature_valid(int16_t temperature_x2)
{
    return temperature_x2 >= -80 && temperature_x2 <= 200;
}

static bool is_humidity_valid(uint32_t humidity)
{
    return humidity <= 100u;
}

/* =========================================================================
 * FORWARD DECLARATIONS
 * ========================================================================= */

static void state_init_enter(void);
static const struct state_t* state_init_process(enum event_t event);

static void state_temperature_enter(void);
static const struct state_t* state_temperature_process(enum event_t event);

static void state_humidity_enter(void);
static const struct state_t* state_humidity_process(enum event_t event);

static void state_error_enter(void);
static const struct state_t* state_error_process(enum event_t event);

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

static const struct state_t state_error = {
    .enter = state_error_enter,
    .process = state_error_process,
    .exit = NULL,
};

static struct state_machine_t fsm = {
    .actual_state = &state_init,
};

static uint32_t sensor_fail_cnt_ = 0;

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

    if (EVT_ERROR == event)
    {
        return &state_error;
    }

    return NULL;
}

/* =========================================================================
 * STATE: TEMPERATURE
 * ========================================================================= */

static void state_temperature_enter(void)
{
    sensor_fail_cnt_ = 0u;
    int16_t temperature = hal_sensor_get_temperature();
    if (is_temperature_valid(temperature))
    {
        hal_display_show_temperature(temperature);
    }
}

static const struct state_t* state_temperature_process(enum event_t event)
{
    const struct state_t* next_state = NULL;
    if (EVT_SENSOR_READ_COMPLETE == event)
    {
        int16_t temperature = hal_sensor_get_temperature();
        if (is_temperature_valid(temperature))
        {
            hal_display_show_temperature(temperature);
        }
        else
        {
            sensor_fail_cnt_++;
            if (sensor_fail_cnt_ > 3u)
            {
                app_os_post(EVT_ERROR);
            }
        }
    }
    else if (EVT_BUTTON_SHORT_PRESS == event)
    {
        next_state = &state_humidity;
    }
    else if (EVT_ERROR == event)
    {
        next_state = &state_error;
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
    sensor_fail_cnt_ = 0u;
    uint32_t humidity = hal_sensor_get_humidity();
    if (is_humidity_valid(humidity))
    {
        hal_display_show_humidity(humidity);
    }
}

static const struct state_t* state_humidity_process(enum event_t event)
{
    const struct state_t* next_state = NULL;
    if (EVT_SENSOR_READ_COMPLETE == event)
    {
        uint32_t humidity = hal_sensor_get_humidity();
        if (is_humidity_valid(humidity))
        {
            hal_display_show_humidity(humidity);
        }
        else
        {
            sensor_fail_cnt_++;
            if (sensor_fail_cnt_ > 3u)
            {
                app_os_post(EVT_ERROR);
            }
        }
    }
    else if (EVT_BUTTON_SHORT_PRESS == event)
    {
        next_state = &state_temperature;
    }
    else if (EVT_ERROR == event)
    {
        next_state = &state_error;
    }
    else
    {
        // Event not handled
    }
    return next_state;
}

/* =========================================================================
 * STATE: ERROR
 * ========================================================================= */

static void state_error_enter(void)
{
    hal_display_show_error();
}

static const struct state_t* state_error_process(enum event_t event)
{
    const struct state_t* next_state = NULL;
    if (EVT_SENSOR_READ_COMPLETE == event)
    {
        int16_t temperature = hal_sensor_get_temperature();
        if (is_temperature_valid(temperature))
        {
            app_os_post(EVT_RECOVERED);
        }
    }
    else if (EVT_RECOVERED == event)
    {
        next_state = &state_temperature;
    }
    else
    {
        // Event not handled
    }
    return next_state;
}
