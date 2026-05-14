#include "hal_display.h"

#include "bsp.h"

#include "msp430fr4133.h"

#include <stddef.h>
#include <stdint.h>

// Segment bits
#define SEG_A (0x01U)
#define SEG_B (0x02U)
#define SEG_C (0x04U)
#define SEG_D (0x08U)
#define SEG_E (0x10U)
#define SEG_F (0x20U)
#define SEG_G (0x40U)
#define DOT   (0x80U)

// Indexes into seven_seg_bcd_codes[]
#define IDX_DOT     (10U)
#define IDX_A       (11U)
#define IDX_B       (12U)
#define IDX_C       (13U)
#define IDX_D       (14U)
#define IDX_E       (15U)
#define IDX_F       (16U)
#define IDX_G       (9U)  // same segments as "9"
#define IDX_H       (17U)
#define IDX_I       (18U)
#define IDX_J       (19U)
#define IDX_L       (20U)
#define IDX_N       (21U)
#define IDX_O       (22U)
#define IDX_P       (23U)
#define IDX_R       (24U)
#define IDX_S       (5U)  // same segments as "5"
#define IDX_T       (25U)
#define IDX_U       (26U)
#define IDX_Y       (27U)
#define IDX_DEG     (28U)
#define IDX_PERCENT (29U)
#define IDX_MINUS   (30U)
#define IDX_VOID    (31U)

typedef enum
{
    e_lcd_memory_main,
    e_lcd_memory_backup
} lcd_memory_t;

static const uint16_t seven_seg_bcd_codes[32] = {
    SEG_A + SEG_B + SEG_C + SEG_D + SEG_E + SEG_F,          // "0"
    SEG_B + SEG_C,                                          // "1"
    SEG_A + SEG_B + SEG_D + SEG_E + SEG_G,                  // "2"
    SEG_A + SEG_B + SEG_C + SEG_D + SEG_G,                  // "3"
    SEG_B + SEG_C + SEG_F + SEG_G,                          // "4"
    SEG_A + SEG_C + SEG_D + SEG_F + SEG_G,                  // "5"
    SEG_A + SEG_C + SEG_D + SEG_E + SEG_F + SEG_G,          // "6"
    SEG_A + SEG_B + SEG_C,                                  // "7"
    SEG_A + SEG_B + SEG_C + SEG_D + SEG_E + SEG_F + SEG_G,  // "8"
    SEG_A + SEG_B + SEG_C + SEG_D + SEG_F + SEG_G,          // "9", "g"
    DOT,                                                    // "."
    SEG_A + SEG_B + SEG_C + SEG_E + SEG_F + SEG_G,          // "A"
    SEG_C + SEG_D + SEG_E + SEG_F + SEG_G,                  // "b"
    SEG_A + SEG_D + SEG_E + SEG_F,                          // "C"
    SEG_B + SEG_C + SEG_D + SEG_E + SEG_G,                  // "d"
    SEG_A + SEG_D + SEG_E + SEG_F + SEG_G,                  // "E"
    SEG_A + SEG_E + SEG_F + SEG_G,                          // "F"
    SEG_C + SEG_E + SEG_F + SEG_G,                          // "h"
    SEG_E + SEG_F,                                          // "I"
    SEG_B + SEG_C + SEG_D,                                  // "J"
    SEG_D + SEG_E + SEG_F,                                  // "L"
    SEG_C + SEG_E + SEG_G,                                  // "n"
    SEG_C + SEG_D + SEG_E + SEG_G,                          // "o"
    SEG_A + SEG_B + SEG_E + SEG_F + SEG_G,                  // "P"
    SEG_E + SEG_G,                                          // "r"
    SEG_D + SEG_E + SEG_F + SEG_G,                          // "t"
    SEG_B + SEG_C + SEG_D + SEG_E + SEG_F,                  // "U"
    SEG_B + SEG_C + SEG_D + SEG_F + SEG_G,                  // "y"
    SEG_A + SEG_B + SEG_F + SEG_G,                          // "°"
    SEG_C + SEG_F,                                          // "%"
    SEG_G,                                                  // "-"
    0,                                                      // " "
};

static void lcd_set_digit_main_memory(uint16_t code, uint16_t position);
static void lcd_set_digit_back_memory(uint16_t code, uint16_t position);
static void lcd_set_memory(uint16_t code, uint16_t position, lcd_memory_t memory);
static void lcd_set_dot(uint16_t position, lcd_memory_t memory);
static inline void lcd_set_or_clear_seg(uint16_t code, uint16_t seg, lcd_address_t address, uint16_t bit);
static void lcd_display_integer(int16_t integer, uint16_t unit, lcd_memory_t memory);
static inline void lcd_clear_display(void);
static inline void lcd_on(void);
static inline void lcd_show_memory(lcd_memory_t memory);
static inline void lcd_display_all_segments(void);

static inline void lcd_clear_display(void)
{
    LCDMEMCTL |= LCDCLRM + LCDCLRBM;
}

static inline void lcd_on(void)
{
    LCDCTL0 |= LCDON + LCDSON;
}

static inline void lcd_show_memory(lcd_memory_t memory)
{
    if (memory == e_lcd_memory_backup)
    {
        LCDMEMCTL |= LCDDISP;
    }
    else
    {
        LCDMEMCTL &= ~LCDDISP;
    }
}

static inline void lcd_display_all_segments(void)
{
    uint16_t i;
    for (i = 0U; i < BSP_LCD_N_DIGITS; i++)
    {
        lcd_set_digit_main_memory(8U, i);
        lcd_set_digit_back_memory(8U, i);
        lcd_set_dot(i, e_lcd_memory_main);
        lcd_set_dot(i, e_lcd_memory_backup);
    }
}

void hal_display_init(void)
{
    bsp_lcd_hw_init();
}

void hal_display_show_splash(void)
{
    lcd_clear_display();
    lcd_display_all_segments();
    lcd_show_memory(e_lcd_memory_main);
    lcd_on();
}

void hal_display_show_temperature(int16_t temp_x2)
{
#if BSP_LCD_N_DIGITS >= 4
    uint16_t neg = (temp_x2 < 0) ? 1U : 0U;
    int16_t abs_x2 = neg ? (int16_t)(-temp_x2) : temp_x2;
    uint16_t tenths = (abs_x2 & 1U) ? 5U : 0U;
    uint16_t int_part = (uint16_t)(abs_x2 >> 1);

    if (int_part > 99U || (neg && int_part > 9U))
    {
        lcd_set_memory(IDX_MINUS, 0U, e_lcd_memory_main);
        lcd_set_memory(IDX_MINUS, 1U, e_lcd_memory_main);
        lcd_set_memory(IDX_MINUS, 2U, e_lcd_memory_main);
        lcd_set_memory(IDX_DEG, 3U, e_lcd_memory_main);
        lcd_show_memory(e_lcd_memory_main);
        return;
    }

    if (neg)
    {
        lcd_set_memory(IDX_MINUS, 0U, e_lcd_memory_main);
        lcd_set_memory(int_part, 1U, e_lcd_memory_main);
    }
    else
    {
        uint16_t tens = int_part / 10U;
        lcd_set_memory(tens == 0U ? IDX_VOID : tens, 0U, e_lcd_memory_main);
        lcd_set_memory(int_part % 10U, 1U, e_lcd_memory_main);
    }
    lcd_set_dot(1U, e_lcd_memory_main);
    lcd_set_memory(tenths, 2U, e_lcd_memory_main);
    lcd_set_memory(IDX_DEG, 3U, e_lcd_memory_main);
#else
    int16_t t_int = (temp_x2 >= 0) ? (int16_t)((temp_x2 + 1) >> 1)
                                    : (int16_t)((temp_x2 - 1) >> 1);
    lcd_display_integer(t_int, IDX_DEG, e_lcd_memory_main);
#endif
    lcd_show_memory(e_lcd_memory_main);
}

void hal_display_show_humidity(uint32_t humidity)
{
#if BSP_LCD_N_DIGITS >= 4
    uint16_t tens = (uint16_t)humidity / 10U;
    uint16_t units = (uint16_t)humidity % 10U;

    lcd_set_memory(tens == 0U ? IDX_VOID : tens, 0U, e_lcd_memory_backup);
    lcd_set_memory(units, 1U, e_lcd_memory_backup);
    lcd_set_memory(IDX_R, 2U, e_lcd_memory_backup);
    lcd_set_memory(IDX_H, 3U, e_lcd_memory_backup);
#else
    lcd_display_integer((int16_t)humidity, IDX_H, e_lcd_memory_backup);
#endif
    lcd_show_memory(e_lcd_memory_backup);
}

void hal_display_show_error(void)
{
    lcd_set_memory(IDX_E, 0U, e_lcd_memory_main);
    lcd_set_memory(4U, 1U, e_lcd_memory_main);
    lcd_set_memory(2U, 2U, e_lcd_memory_main);

    lcd_set_memory(IDX_E, 0U, e_lcd_memory_backup);
    lcd_set_memory(4U, 1U, e_lcd_memory_backup);
    lcd_set_memory(2U, 2U, e_lcd_memory_backup);

#if BSP_LCD_N_DIGITS >= 4
    lcd_set_memory(IDX_VOID, 3U, e_lcd_memory_main);
    lcd_set_memory(IDX_VOID, 3U, e_lcd_memory_backup);
#endif
}

static void lcd_display_integer(int16_t integer, uint16_t unit, lcd_memory_t memory)
{
    uint16_t lcd_disp_tens = 0U;
    uint16_t lcd_disp_units = 0U;

    if (integer < 0)
    {
        lcd_disp_tens = IDX_MINUS;
        if (integer < -9)
        {
            lcd_disp_units = IDX_MINUS;
        }
        else
        {
            integer = -integer;
            lcd_disp_units = (uint16_t)integer;
        }
    }
    else
    {
        lcd_disp_tens = (uint16_t)integer / 10U;
        lcd_disp_units = (uint16_t)integer % 10U;
        if (lcd_disp_tens == 0U)
        {
            lcd_disp_tens = IDX_VOID;
        }
    }

    lcd_set_memory(lcd_disp_tens, 0U, memory);
    lcd_set_memory(lcd_disp_units, 1U, memory);
    lcd_set_memory(unit, 2U, memory);
}

static void lcd_set_memory(uint16_t code, uint16_t position, lcd_memory_t memory)
{
    if (memory == e_lcd_memory_backup)
    {
        lcd_set_digit_back_memory(code, position);
    }
    else
    {
        lcd_set_digit_main_memory(code, position);
    }
}

static void lcd_set_dot(uint16_t position, lcd_memory_t memory)
{
    if (position < BSP_LCD_N_DOTS)
    {
        lcd_address_t addr = (memory == e_lcd_memory_backup)
                                 ? BSP_LCD_DOT_BMEM[position]
                                 : BSP_LCD_DOT_MEM[position];
        *addr |= (uint8_t)BSP_LCD_DOT_BITS[position];
    }
}

static void lcd_set_digit_main_memory(uint16_t code, uint16_t position)
{
    code = seven_seg_bcd_codes[code];

    lcd_set_or_clear_seg(code, SEG_A, BSP_LCD_A_MEM[position], BSP_LCD_A_BITS[position]);
    lcd_set_or_clear_seg(code, SEG_B, BSP_LCD_B_MEM[position], BSP_LCD_B_BITS[position]);
    lcd_set_or_clear_seg(code, SEG_C, BSP_LCD_C_MEM[position], BSP_LCD_C_BITS[position]);
    lcd_set_or_clear_seg(code, SEG_D, BSP_LCD_D_MEM[position], BSP_LCD_D_BITS[position]);
    lcd_set_or_clear_seg(code, SEG_E, BSP_LCD_E_MEM[position], BSP_LCD_E_BITS[position]);
    lcd_set_or_clear_seg(code, SEG_F, BSP_LCD_F_MEM[position], BSP_LCD_F_BITS[position]);
    lcd_set_or_clear_seg(code, SEG_G, BSP_LCD_G_MEM[position], BSP_LCD_G_BITS[position]);
    if (position < BSP_LCD_N_DOTS)
    {
        lcd_set_or_clear_seg(code, DOT, BSP_LCD_DOT_MEM[position], BSP_LCD_DOT_BITS[position]);
    }
}

static void lcd_set_digit_back_memory(uint16_t code, uint16_t position)
{
    code = seven_seg_bcd_codes[code];

    lcd_set_or_clear_seg(code, SEG_A, BSP_LCD_A_BMEM[position], BSP_LCD_A_BITS[position]);
    lcd_set_or_clear_seg(code, SEG_B, BSP_LCD_B_BMEM[position], BSP_LCD_B_BITS[position]);
    lcd_set_or_clear_seg(code, SEG_C, BSP_LCD_C_BMEM[position], BSP_LCD_C_BITS[position]);
    lcd_set_or_clear_seg(code, SEG_D, BSP_LCD_D_BMEM[position], BSP_LCD_D_BITS[position]);
    lcd_set_or_clear_seg(code, SEG_E, BSP_LCD_E_BMEM[position], BSP_LCD_E_BITS[position]);
    lcd_set_or_clear_seg(code, SEG_F, BSP_LCD_F_BMEM[position], BSP_LCD_F_BITS[position]);
    lcd_set_or_clear_seg(code, SEG_G, BSP_LCD_G_BMEM[position], BSP_LCD_G_BITS[position]);
    if (position < BSP_LCD_N_DOTS)
    {
        lcd_set_or_clear_seg(code, DOT, BSP_LCD_DOT_BMEM[position], BSP_LCD_DOT_BITS[position]);
    }
}

static inline void lcd_set_or_clear_seg(uint16_t code, uint16_t seg, lcd_address_t address, uint16_t bit)
{
    if (code & seg)
    {
        *address |= (uint8_t)bit;
    }
    else
    {
        *address &= (uint8_t)(~bit);
    }
}
