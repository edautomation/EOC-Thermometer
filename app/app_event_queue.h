#ifndef APP_EVENT_QUEUE_
#define APP_EVENT_QUEUE_

#include <stdbool.h>
#include <stdint.h>

void app_event_queue_init(void);
bool app_event_queue_is_empty(void);
void app_event_queue_push(uint8_t event);
void app_event_queue_pop(uint8_t* const event);

#endif  // APP_EVENT_QUEUE_
