#ifndef APP_FSM_H_
#define APP_FSM_H_

#include "app_os.h"

#include <stdint.h>

struct state_t
{
    void (*enter)(void);                                   // Optional, may be NULL
    const struct state_t* (*process)(enum event_t event);  // Mandatory, must NOT be NULL
    void (*exit)(void);                                    // Optional, may be NULL
};

struct state_machine_t
{
    const struct state_t* actual_state;  // MUST be assigned at definition
};

void app_fsm_start(struct state_machine_t* const sm);
void app_fsm_dispatch(struct state_machine_t* const sm, enum event_t event);

#endif  // APP_FSM_H_
