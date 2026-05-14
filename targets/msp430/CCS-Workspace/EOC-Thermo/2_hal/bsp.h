/*
 * bsp.h - Board Support Package
 *
 * Pin and address definitions that differ between board revisions.
 * Include this header in any module that needs board-specific resources.
 * Link in the matching bsp_revX.c for the target board.
 */

#ifndef BSP_H_
#define BSP_H_

#include <stdint.h>
#include "msp430fr4133.h"

/* -------------------------------------------------------------------------
 * Board-specific pin definitions
 * ------------------------------------------------------------------------- */

#ifdef REV2

// Button
#define BSP_BUTTON_PORT (1U)
#define BSP_BUTTON_BIT  (BIT1)

// Temperature/humidity sensor interrupt
#define BSP_SENSOR_INT_PORT (1U)
#define BSP_SENSOR_INT_BIT  (BIT0)

// I2C
#define BSP_I2C_SDA_BIT  (BIT2)
#define BSP_I2C_SCL_BIT  (BIT3)
#define BSP_I2C_SDA_DIR  (P5DIR)
#define BSP_I2C_SCL_DIR  (P5DIR)
#define BSP_I2C_SDA_SEL0 (P5SEL0)
#define BSP_I2C_SCL_SEL0 (P5SEL0)

// Temperature/humidity sensor
#define BSP_SENSOR_I2C_ADDRESS (0x0040u)

// LCD display
#define BSP_LCD_N_DIGITS (3U)
#define BSP_LCD_N_DOTS   (2U)

#elif REV4

// Button
#define BSP_BUTTON_PORT        (2U)
#define BSP_BUTTON_BIT         (BIT0)

// Temperature/humidity sensor interrupt
#define BSP_SENSOR_INT_PORT    (1U)
#define BSP_SENSOR_INT_BIT     (BIT0)

// I2C
#define BSP_I2C_SDA_BIT        (BIT2)
#define BSP_I2C_SCL_BIT        (BIT3)
#define BSP_I2C_SDA_DIR        (P5DIR)
#define BSP_I2C_SCL_DIR        (P5DIR)
#define BSP_I2C_SDA_SEL0       (P5SEL0)
#define BSP_I2C_SCL_SEL0       (P5SEL0)

// Temperature/humidity sensor
#define BSP_SENSOR_I2C_ADDRESS (0x0040u)

// LCD display
#define BSP_LCD_N_DIGITS       (4U)
#define BSP_LCD_N_DOTS         (3U)

#else

// Launchpad
#define BSP_BUTTON_PORT (1U)
#define BSP_BUTTON_BIT  (BIT2)

#endif

#ifndef LAUNCHPAD
/* -------------------------------------------------------------------------
 * LCD memory mapping — segment bit positions and register addresses.
 * Defined in bsp_revX.c;
 * ------------------------------------------------------------------------- */

typedef volatile unsigned char* lcd_address_t;

extern const uint16_t BSP_LCD_A_BITS[BSP_LCD_N_DIGITS];
extern const uint16_t BSP_LCD_B_BITS[BSP_LCD_N_DIGITS];
extern const uint16_t BSP_LCD_C_BITS[BSP_LCD_N_DIGITS];
extern const uint16_t BSP_LCD_D_BITS[BSP_LCD_N_DIGITS];
extern const uint16_t BSP_LCD_E_BITS[BSP_LCD_N_DIGITS];
extern const uint16_t BSP_LCD_F_BITS[BSP_LCD_N_DIGITS];
extern const uint16_t BSP_LCD_G_BITS[BSP_LCD_N_DIGITS];
extern const uint16_t BSP_LCD_DOT_BITS[BSP_LCD_N_DOTS];

extern const lcd_address_t BSP_LCD_A_MEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_B_MEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_C_MEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_D_MEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_E_MEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_F_MEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_G_MEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_DOT_MEM[BSP_LCD_N_DOTS];

extern const lcd_address_t BSP_LCD_A_BMEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_B_BMEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_C_BMEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_D_BMEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_E_BMEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_F_BMEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_G_BMEM[BSP_LCD_N_DIGITS];
extern const lcd_address_t BSP_LCD_DOT_BMEM[BSP_LCD_N_DOTS];

void bsp_lcd_hw_init(void);
#endif

#endif  // BSP_H_
