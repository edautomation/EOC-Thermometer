#ifndef APP_CONTROLLER_H_
#define APP_CONTROLLER_H_

#include "app_os.h"

void app_controller_init(void);
void app_controller_dispatch(enum event_t event);

#endif  // APP_CONTROLLER_H_
