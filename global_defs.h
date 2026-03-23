#ifndef GLOBAL_DEFS_H_
#define GLOBAL_DEFS_H_

#include <stdbool.h>
#include <stdint.h>

#define SENSOR_READ_INTERVAL_MS 1000

#ifndef NDEBUG
#define ASSERT(x) assert_func((x), __FILE__, __LINE__);
#else
#define ASSERT(x)
#endif

void assert_func(bool condition, const char* file, uint32_t line);

#endif  // GLOBAL_DEFS_H_
