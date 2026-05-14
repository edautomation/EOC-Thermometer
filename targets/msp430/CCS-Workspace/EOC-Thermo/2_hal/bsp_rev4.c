/*
 * bsp_rev4.c - Board Support Package for thermoboard rev4
 */

#include "bsp.h"

// Check LCD pin on schematic, corresponding bit and memory register in datasheet p.491
// For L<odd>, set BIT4 in the bits array, and address LCDM[(Lx-1)/2]
// For L<even>, set BIT0 in the bits array, and address LCDM[Lx/2]
//
//  --------------------------------------------
// |      |  Digit1  Digit2  Digit3  Digit4     |
// | ------------------------------------------ |
// | SegA |  L13     L19     L4      L0         |
// | SegB |  L12     L8      L3      L39        |
// | SegC |  L19     L28     L32     L38        |
// | SegD |  L18     L27     L31     L37        |
// | SegE |  L17     L26     L30     L36        |
// | SegF |  L14     L10     L5      L1         |
// | SegG |  L15     L11     L6      L2         |
// | DOT  |  L25     L29     L33     L7 (COL)   |
//  --------------------------------------------

const uint16_t BSP_LCD_A_BITS[BSP_LCD_N_DIGITS] = {BIT4, BIT4, BIT0, BIT0};
const uint16_t BSP_LCD_B_BITS[BSP_LCD_N_DIGITS] = {BIT0, BIT0, BIT4, BIT4};
const uint16_t BSP_LCD_C_BITS[BSP_LCD_N_DIGITS] = {BIT4, BIT0, BIT0, BIT0};
const uint16_t BSP_LCD_D_BITS[BSP_LCD_N_DIGITS] = {BIT0, BIT4, BIT4, BIT4};
const uint16_t BSP_LCD_E_BITS[BSP_LCD_N_DIGITS] = {BIT4, BIT0, BIT0, BIT0};
const uint16_t BSP_LCD_F_BITS[BSP_LCD_N_DIGITS] = {BIT0, BIT0, BIT4, BIT4};
const uint16_t BSP_LCD_G_BITS[BSP_LCD_N_DIGITS] = {BIT4, BIT4, BIT0, BIT0};
const uint16_t BSP_LCD_DOT_BITS[BSP_LCD_N_DOTS] = {BIT4, BIT4, BIT4};

// Main memory
const lcd_address_t BSP_LCD_A_MEM[BSP_LCD_N_DIGITS] = {&LCDM6, &LCDM9, &LCDM2, &LCDM0};
const lcd_address_t BSP_LCD_B_MEM[BSP_LCD_N_DIGITS] = {&LCDM6, &LCDM4, &LCDM1, &LCDM19};
const lcd_address_t BSP_LCD_C_MEM[BSP_LCD_N_DIGITS] = {&LCDM9, &LCDM14, &LCDM16, &LCDM19};
const lcd_address_t BSP_LCD_D_MEM[BSP_LCD_N_DIGITS] = {&LCDM9, &LCDM13, &LCDM15, &LCDM18};
const lcd_address_t BSP_LCD_E_MEM[BSP_LCD_N_DIGITS] = {&LCDM8, &LCDM13, &LCDM15, &LCDM18};
const lcd_address_t BSP_LCD_F_MEM[BSP_LCD_N_DIGITS] = {&LCDM7, &LCDM5, &LCDM2, &LCDM0};
const lcd_address_t BSP_LCD_G_MEM[BSP_LCD_N_DIGITS] = {&LCDM7, &LCDM5, &LCDM3, &LCDM1};
const lcd_address_t BSP_LCD_DOT_MEM[BSP_LCD_N_DOTS] = {&LCDM12, &LCDM14, &LCDM16};

// Backup memory
const lcd_address_t BSP_LCD_A_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM6, &LCDBM9, &LCDBM2, &LCDBM0};
const lcd_address_t BSP_LCD_B_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM6, &LCDBM4, &LCDBM1, &LCDBM19};
const lcd_address_t BSP_LCD_C_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM9, &LCDBM14, &LCDBM16, &LCDBM19};
const lcd_address_t BSP_LCD_D_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM9, &LCDBM13, &LCDBM15, &LCDBM18};
const lcd_address_t BSP_LCD_E_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM8, &LCDBM13, &LCDBM15, &LCDBM18};
const lcd_address_t BSP_LCD_F_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM7, &LCDBM5, &LCDBM2, &LCDBM0};
const lcd_address_t BSP_LCD_G_BMEM[BSP_LCD_N_DIGITS] = {&LCDBM7, &LCDBM5, &LCDBM3, &LCDBM1};
const lcd_address_t BSP_LCD_DOT_BMEM[BSP_LCD_N_DOTS] = {&LCDBM12, &LCDBM14, &LCDBM16};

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
    LCDPCTL0 = 0xFFFFu;  // L00 - L15
    LCDPCTL1 = 0xFE2Fu;  // L16 - L19 & L21 & L25 - L31
    LCDPCTL2 = 0x01F3U;  // L32 - L33 & L36-39

    // Set COM, both in main and backup memories
    LCDCSSEL1 = LCDCSS16 + LCDCSS21;  // L16 & L21: both COM0
    LCDM8 = BIT0;                     // Main memory, L16
    LCDBM8 = BIT0;                    // Backup memory
    LCDM10 = BIT4;                    // Main memory, L21
    LCDBM10 = BIT4;                   // Backup memory

    // Clear memories
    LCDMEMCTL |= LCDCLRM + LCDCLRBM;
}
