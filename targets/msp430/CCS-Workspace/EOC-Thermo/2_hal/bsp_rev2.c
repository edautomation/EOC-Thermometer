/*
 * bsp_rev2.c - Board Support Package for thermoboard rev2
 */

#include "bsp.h"

// Check LCD pin on schematic, corresponding bit and memory register in datasheet p.491
// For L<odd>, set BIT4 in the bits array, and address LCDM[(Lx-1)/2]
// For L<even>, set BIT0 in the bits array, and address LCDM[Lx/2]
//
//  --------------------------------
// |      |  Digit1  Digit2  Digit3 |
// |--------------------------------|
// | SegA |  L31     L27     L21    |
// | SegB |  L32     L26     L20    |
// | SegC |  L09     L15     L19    |
// | SegD |  L10     L14     L18    |
// | SegE |  L11     L13     L17    |
// | SegF |  L30     L28     L24    |
// | SegG |  L29     L33     L25    |
// | DOT  |  L08     L16            |
//  --------------------------------

const uint16_t BSP_LCD_A_BITS[BSP_LCD_N_DIGITS] = {BIT4, BIT4, BIT4};
const uint16_t BSP_LCD_B_BITS[BSP_LCD_N_DIGITS] = {BIT0, BIT0, BIT0};
const uint16_t BSP_LCD_C_BITS[BSP_LCD_N_DIGITS] = {BIT4, BIT4, BIT4};
const uint16_t BSP_LCD_D_BITS[BSP_LCD_N_DIGITS] = {BIT0, BIT0, BIT0};
const uint16_t BSP_LCD_E_BITS[BSP_LCD_N_DIGITS] = {BIT4, BIT4, BIT4};
const uint16_t BSP_LCD_F_BITS[BSP_LCD_N_DIGITS] = {BIT0, BIT0, BIT0};
const uint16_t BSP_LCD_G_BITS[BSP_LCD_N_DIGITS] = {BIT4, BIT4, BIT4};
const uint16_t BSP_LCD_DOT_BITS[BSP_LCD_N_DOTS] = {BIT0, BIT0};

// Main memory
const lcd_address_t BSP_LCD_A_MEM[BSP_LCD_N_DIGITS] = {&LCDM15, &LCDM13, &LCDM10};
const lcd_address_t BSP_LCD_B_MEM[BSP_LCD_N_DIGITS] = {&LCDM16, &LCDM13, &LCDM10};
const lcd_address_t BSP_LCD_C_MEM[BSP_LCD_N_DIGITS] = {&LCDM4, &LCDM7, &LCDM9};
const lcd_address_t BSP_LCD_D_MEM[BSP_LCD_N_DIGITS] = {&LCDM5, &LCDM7, &LCDM9};
const lcd_address_t BSP_LCD_E_MEM[BSP_LCD_N_DIGITS] = {&LCDM5, &LCDM6, &LCDM8};
const lcd_address_t BSP_LCD_F_MEM[BSP_LCD_N_DIGITS] = {&LCDM15, &LCDM14, &LCDM12};
const lcd_address_t BSP_LCD_G_MEM[BSP_LCD_N_DIGITS] = {&LCDM14, &LCDM16, &LCDM12};
const lcd_address_t BSP_LCD_DOT_MEM[BSP_LCD_N_DOTS] = {&LCDM4, &LCDM8};

// Backup memory
const lcd_address_t BSP_LCD_A_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM15, &LCDBM13, &LCDBM10};
const lcd_address_t BSP_LCD_B_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM16, &LCDBM13, &LCDBM10};
const lcd_address_t BSP_LCD_C_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM4, &LCDBM7, &LCDBM9};
const lcd_address_t BSP_LCD_D_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM5, &LCDBM7, &LCDBM9};
const lcd_address_t BSP_LCD_E_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM5, &LCDBM6, &LCDBM8};
const lcd_address_t BSP_LCD_F_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM15, &LCDBM14, &LCDBM12};
const lcd_address_t BSP_LCD_G_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM14, &LCDBM16, &LCDBM12};
const lcd_address_t BSP_LCD_DOT_BMEM[BSP_LCD_N_DOTS] = {&LCDBM4, &LCDBM8};

void bsp_lcd_hw_init(void)
{
    // Turn off for config
    LCDCTL0 &= ~LCDON;

    // LCD power pin enabled : LCDCAP0, LCDCAP1, R23, R33
    SYSCFG2 |= LCDPCTL;

    // Voltage control
    LCDVCTL = LCDCPFSEL0 + LCDCPFSEL1 + VLCD_15 + LCDCPEN + LCDREFEN;
    LCDVCTL |= LCDREFMODE;

    // Set pins to LCD function (LCD_E port control register)
    LCDPCTL0 = 0xFF00U;  // L08 - L15
    LCDPCTL1 = 0xFF3FU;  // L16 - L21 & L24 - L31
    LCDPCTL2 = 0x0003U;  // L32 - L33

    // Set COM, both in main and backup memories
    LCDCSSEL0 = LCDCSS12;
    LCDM6 = 0x0001U;   // Main memory
    LCDBM6 = 0x0001U;  // Backup memory

    // Clear memories
    LCDMEMCTL |= LCDCLRM + LCDCLRBM;
}
