#include "global_defs.h"

void assert_func(bool condition, const char* file, uint32_t line)
{
    if (!condition)
    {
        (void)file;
        (void)line;
        volatile uint8_t cnt = 0;
        while (1)
        {
            // Let the watchdog do its job
            cnt++;
        }
    }
}
