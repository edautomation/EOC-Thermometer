extern "C" {
#include "global_defs.h"
#include "hal_mcu.h"
}

#include <mutex>
#include <thread>

namespace
{
std::recursive_mutex critical_section_mutex_{};
std::thread::id critical_section_owner_id_{};
int critical_section_depth_ = 0;
}  // namespace

extern "C" void ENTER_CRITICAL_SECTION()
{
    critical_section_mutex_.lock();
    critical_section_owner_id_ = std::this_thread::get_id();
    critical_section_depth_++;
}

extern "C" void EXIT_CRITICAL_SECTION()
{
    ASSERT(std::this_thread::get_id() == critical_section_owner_id_);
    ASSERT(critical_section_depth_ > 0);

    // Now safe to unlock
    --critical_section_depth_;
    if (critical_section_depth_ == 0)
    {
        critical_section_owner_id_ = std::thread::id{};
    }
    critical_section_mutex_.unlock();
}

extern "C" void hal_mcu_init_clocks()
{
}

extern "C" void hal_mcu_disable_interrupts()
{
}

extern "C" void hal_mcu_enable_interrupts()
{
}

// TODO: Implement watchdog functions with separate thread to simulate watchdog behavior
extern "C" void hal_mcu_wdg_init()
{
}
extern "C" void hal_mcu_wdg_start()
{
}
extern "C" void hal_mcu_wdg_stop()
{
}
extern "C" void hal_mcu_wdg_service()
{
}
extern "C" void hal_mcu_doze()
{
    std::this_thread::yield();
}

extern "C" void hal_mcu_sleep()
{
}

extern "C" void hal_mcu_sleep_deep()
{
}
