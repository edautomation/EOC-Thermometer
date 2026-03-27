/**
 * @file hal_mcu.h
 * @brief Hardware Abstraction Layer for MCU-level services.
 *
 * Provides an interface for core MCU services: clock initialization,
 * interrupt control, watchdog management, and power modes.
 */

#ifndef HAL_MCU_H_
#define HAL_MCU_H_

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Enter a critical section by disabling interrupts.
 *
 * Must be paired with a matching EXIT_CRITICAL_SECTION(). Critical sections
 * should be kept as short as possible to minimize interrupt latency.
 */
void ENTER_CRITICAL_SECTION(void);

/**
 * @brief Exit a critical section by re-enabling interrupts.
 *
 * Must be called after every ENTER_CRITICAL_SECTION().
 */
void EXIT_CRITICAL_SECTION(void);

/**
 * @brief Initialize the MCU clocks.
 *
 * Configures the system clock sources and dividers. Must be called
 * before any peripheral initialization.
 */
void hal_mcu_init_clocks(void);

/**
 * @brief Enable global interrupts.
 */
void hal_mcu_enable_interrupts(void);

/**
 * @brief Disable global interrupts.
 */
void hal_mcu_disable_interrupts(void);

/**
 * @brief Initialize the watchdog timer.
 *
 * Configures the watchdog peripheral. Must be called before
 * hal_mcu_wdg_start().
 */
void hal_mcu_wdg_init(void);

/**
 * @brief Start the watchdog timer.
 *
 * Once started, the watchdog must be serviced regularly with
 * hal_mcu_wdg_service() to prevent a system reset.
 */
void hal_mcu_wdg_start(void);

/**
 * @brief Stop the watchdog timer.
 *
 * Disables the watchdog. Note: on some MCUs the watchdog cannot be
 * stopped once started; check the target datasheet.
 */
void hal_mcu_wdg_stop(void);

/**
 * @brief Service (kick) the watchdog timer.
 *
 * Resets the watchdog counter to prevent a watchdog-triggered reset.
 * Must be called periodically within the watchdog timeout period.
 */
void hal_mcu_wdg_service(void);

/**
 * @brief Enter doze (light sleep) power mode.
 *
 * Halts the CPU while keeping all active peripherals running.
 * The MCU wakes on any enabled interrupt.
 */
void hal_mcu_doze(void);

/**
 * @brief Enter sleep power mode.
 *
 * Halts the CPU and powers down peripherals, keeping only the RTC active.
 * The MCU wakes on an enabled interrupt.
 */
void hal_mcu_sleep(void);

/**
 * @brief Enter deep sleep (power-off) mode.
 *
 * Halts the CPU and powers down all peripherals including the RTC.
 * No interrupt can wake the MCU from this state — only a hardware reset
 * can restore operation. Use this for power-off scenarios.
 */
void hal_mcu_sleep_deep(void);

#endif  // HAL_MCU_H_
