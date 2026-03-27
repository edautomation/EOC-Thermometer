#ifndef HAL_BUTTON_H_
#define HAL_BUTTON_H_

/**
 * @brief Initialize the button hardware.
 *
 * Configures the button GPIO and its interrupt. When a button press is
 * detected, the interrupt handler must post the appropriate event to notify
 * the application.
 */
void hal_button_init(void);

#endif  // HAL_BUTTON_H_
