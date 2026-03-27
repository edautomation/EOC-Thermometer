#ifndef APP_OS_H_
#define APP_OS_H_

#include <stdint.h>

enum event_t
{
    EVT_INIT_DONE,
    EVT_BUTTON_SHORT_PRESS,
    EVT_SENSOR_READ_COMPLETE,
    EVT_ERROR,
    EVT_RECOVERED,
    EVT_MAX,  // Do not use, it just indicates the total number of events
};

void app_os_init(void);
void app_os_run(void);                 // Call in infinite loop
void app_os_post(enum event_t event);  // Interrupt-safe
void app_os_deinit(void);

#endif  // APP_OS_H_
