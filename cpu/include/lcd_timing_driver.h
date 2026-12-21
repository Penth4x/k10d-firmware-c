#ifndef K10D_LCD_TIMING_DRIVER_H
#define K10D_LCD_TIMING_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

/*
 * LcdTimingDriver (cls_105a1748, sizeof == 0x10, inherits IrqSourceDriverBase)
 * Milbeaut M-4 LCD display timing & sync MMIO controller (0x40040000..0x40040060).
 * Consolidated from cpu/src/126_companion_spi_driver/ (46 functions, 0x10445d6c..0x104464ba).
 */
typedef struct LcdTimingDriver {
    IrqSourceDriverBase base;
} LcdTimingDriver;

_Static_assert(sizeof(LcdTimingDriver) == 0x10, "LcdTimingDriver must be 0x10 bytes");
_Static_assert(offsetof(LcdTimingDriver, base) == 0x00, "LcdTimingDriver.base at 0x00");

/* Lifecycle & vtable slots (0x105a1748 / 0x105a1770) */
LcdTimingDriver *lcd_timing_driver_new(LcdTimingDriver *self);
void             lcd_timing_driver_delete(LcdTimingDriver *self, uint32_t flags);
uint32_t         lcd_timing_driver_open(void);
uint32_t         lcd_timing_driver_close(void);
uint32_t         lcd_timing_driver_irq_noop(uint32_t self_unused);

/* Display output control & timing mode presets (0x10445df8..0x10446106) */
void     lcd_timing_soft_reset(uint32_t self_unused);
void     lcd_timing_disable_output(uint32_t self_unused);
void     lcd_timing_enable_output(uint32_t self_unused);
void     lcd_timing_configure_mode_0(uint32_t self_unused);
void     lcd_timing_configure_mode_1(uint32_t self_unused);
void     lcd_timing_configure_lcd_ntsc(uint32_t self_unused);
void     lcd_timing_configure_pal(uint32_t self_unused);

/* MMIO register accessors (0x40040000..0x40040060) */
void     lcd_timing_write_reg_00(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_02(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_04(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_06(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_08(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_0a(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_0c(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_0e(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_10(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_12(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_14(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_16(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_18(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_1a(uint32_t self_unused, uint8_t val);
void     lcd_timing_write_reg_1b(uint32_t self_unused, uint8_t val);
void     lcd_timing_write_reg_20(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_22(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_24(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_28(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_2a(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_2c(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_2e(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_34(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_36(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_38(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_3a(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_3c(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_3e(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_40(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_42(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_5e(uint32_t self_unused, uint16_t val);
void     lcd_timing_write_reg_60(uint32_t self_unused, uint16_t val);
uint16_t lcd_timing_read_reg_00(void);
uint16_t lcd_timing_read_output_status(uint32_t self_unused);

#endif /* K10D_LCD_TIMING_DRIVER_H */
