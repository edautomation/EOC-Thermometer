#include "app_fsm.h"

#include "global_defs.h"

#include <stddef.h>

void app_fsm_start(struct state_machine_t* const sm)
{
    ASSERT(NULL != sm);
    ASSERT(NULL != sm->actual_state);

    if (NULL != sm->actual_state->enter)
    {
        sm->actual_state->enter();
    }
}

void app_fsm_dispatch(struct state_machine_t* const sm, enum event_t event)
{
    ASSERT(NULL != sm);
    ASSERT(NULL != sm->actual_state);
    ASSERT(NULL != sm->actual_state->process);

    const struct state_t* next_state = sm->actual_state->process(event);
    if (NULL != next_state)
    {
        if (NULL != sm->actual_state->exit)
        {
            sm->actual_state->exit();
        }

        sm->actual_state = next_state;

        if (NULL != next_state->enter)
        {
            next_state->enter();
        }
    }
}
