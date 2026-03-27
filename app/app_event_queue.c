#include "app_event_queue.h"

#include "byte_fifo.h"
#include "global_defs.h"
#include "hal_mcu.h"

#include <stddef.h>

#define BYTE_FIFO_SIZE 64

static uint8_t fifo_data_[BYTE_FIFO_SIZE];
static struct byte_fifo_t fifo_ = {fifo_data_, BYTE_FIFO_SIZE};

void app_event_queue_init(void)
{
    int16_t sts = byte_fifo_init(&fifo_);
    ASSERT(sts == 0);
}

bool app_event_queue_is_empty(void)
{
    ENTER_CRITICAL_SECTION();
    int16_t sts = byte_fifo_is_empty(&fifo_);
    EXIT_CRITICAL_SECTION();

    ASSERT(sts >= 0);
    return (sts > 0);
}

void app_event_queue_push(uint8_t event)
{
    ENTER_CRITICAL_SECTION();
    int32_t n_bytes = byte_fifo_write(&fifo_, &event, 1);
    EXIT_CRITICAL_SECTION();

    ASSERT(n_bytes > 0);
}

void app_event_queue_pop(uint8_t* const event)
{
    ASSERT(NULL != event);

    ENTER_CRITICAL_SECTION();
    int32_t n = byte_fifo_read(&fifo_, event, 1);
    EXIT_CRITICAL_SECTION();

    ASSERT(n >= 0);
}
