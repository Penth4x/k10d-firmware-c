/* ---------------------------------------------------------------------------
 * spi_reg_driver.h — SpiRegDriver (cls_105a0f08, 0x88 bytes, 123 methods)
 *
 * Pentax K10D LCD Panel SPI Register Driver (ServiceRegistry ID 0xa9,
 * owned by SpiRegSubsysMgr, used by OsdDisplayDriver->lcd_panel_drv and
 * dbg_lcd_console). Inherits IrqSourceDriverBase (0x10 B) + embedded
 * RtosMutex (+0x10) + SpiPortDriver/GpioPinDriver handles + 93-byte register
 * shadow cache (+0x24..+0x80) + brightness/state flags (+0x81..+0x84).
 * --------------------------------------------------------------------------- */
#ifndef K10D_SPI_REG_DRIVER_H
#define K10D_SPI_REG_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "irq_driver_base.h"
#include "rtos_mutex.h"
#include "spi_port_driver.h"
#include "gpio_pin_driver.h"

typedef struct SpiRegDriver {
    IrqSourceDriverBase base;              /* +0x00..+0x0f: service_id@0, vtable@4 (0x105a0f08), irq_slot@8 (0x105a0f30) */
    RtosMutex           mutex;             /* +0x10..+0x17: SPI transaction mutex */
    SpiPortDriver      *spi_port;          /* +0x18: SPI port driver (ServiceRegistry 0xb4) */
    GpioPinDriver      *cs_pin;            /* +0x1c: active-low chip select GPIO (ServiceRegistry 0x2c) */
    GpioPinDriver      *reset_pin;         /* +0x20: LCD panel power/reset GPIO (ServiceRegistry 0x2a) */
    uint8_t             reg_shadow[0x5d];  /* +0x24..+0x80: 93-register shadow cache */
    int8_t              brightness_offset; /* +0x81: signed brightness adjustment */
    uint8_t             base_brightness;   /* +0x82: base brightness (init 0x80) */
    uint8_t             shadow_loaded;     /* +0x83: 1 after bulk register upload */
    uint8_t             panel_active;      /* +0x84: 1 when reg 0x11 low-2-bits == 1 */
    uint8_t             _pad_0x85[3];      /* +0x85..+0x87: alignment padding */
} SpiRegDriver;

_Static_assert(offsetof(SpiRegDriver, base) == 0x00, "SpiRegDriver.base");
_Static_assert(offsetof(SpiRegDriver, base.base.service_id) == 0x00, "SpiRegDriver.service_id");
_Static_assert(offsetof(SpiRegDriver, base.base.vtable) == 0x04, "SpiRegDriver.vtable");
_Static_assert(offsetof(SpiRegDriver, base.irq_slot) == 0x08, "SpiRegDriver.irq_slot");
_Static_assert(offsetof(SpiRegDriver, base.irq_slot.vtable) == 0x08, "SpiRegDriver.irq_slot.vtable");
_Static_assert(offsetof(SpiRegDriver, mutex) == 0x10, "SpiRegDriver.mutex");
_Static_assert(offsetof(SpiRegDriver, spi_port) == 0x18, "SpiRegDriver.spi_port");
_Static_assert(offsetof(SpiRegDriver, cs_pin) == 0x1c, "SpiRegDriver.cs_pin");
_Static_assert(offsetof(SpiRegDriver, reset_pin) == 0x20, "SpiRegDriver.reset_pin");
_Static_assert(offsetof(SpiRegDriver, reg_shadow) == 0x24, "SpiRegDriver.reg_shadow");
_Static_assert(offsetof(SpiRegDriver, brightness_offset) == 0x81, "SpiRegDriver.brightness_offset");
_Static_assert(offsetof(SpiRegDriver, base_brightness) == 0x82, "SpiRegDriver.base_brightness");
_Static_assert(offsetof(SpiRegDriver, shadow_loaded) == 0x83, "SpiRegDriver.shadow_loaded");
_Static_assert(offsetof(SpiRegDriver, panel_active) == 0x84, "SpiRegDriver.panel_active");
_Static_assert(sizeof(SpiRegDriver) == 0x88, "SpiRegDriver size");

/* Lifecycle & vtable slots */
uint32_t      spi_reg_driver_init_mutex(SpiRegDriver *self);
uint32_t      spi_reg_driver_reset_state(SpiRegDriver *self);
uint32_t      spi_reg_driver_vslot4_noop(uint32_t self_raw);
SpiRegDriver *spi_reg_driver_new(SpiRegDriver *self);
void          spi_reg_driver_delete(SpiRegDriver *self, uint flags);

/* Panel control, shadow bank & brightness */
void spi_reg_driver_init_gpio(SpiRegDriver *self);
void spi_reg_driver_load_shadow(SpiRegDriver *self, const uint8_t *src, int len);
void spi_reg_driver_upload_shadow(SpiRegDriver *self);
void spi_reg_driver_panel_off(SpiRegDriver *self);
void spi_reg_driver_panel_on(SpiRegDriver *self);
void spi_reg_driver_set_panel_power(SpiRegDriver *self, int enable);
void spi_reg_driver_set_reset_pin(SpiRegDriver *self, int high);
void spi_reg_driver_reset_pin_high(SpiRegDriver *self);
void spi_reg_driver_reset_pin_low(SpiRegDriver *self);
void spi_reg_driver_set_reg20_bit5(SpiRegDriver *self, int enable);
void spi_reg_driver_set_brightness_raw(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_set_brightness_offset(SpiRegDriver *self, int offset);
void spi_reg_driver_poll_reset_pin(SpiRegDriver *self);

/* 93 single-register SPI write wrappers */
void spi_reg_driver_write_reg_11(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_04(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_05(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_10(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_1e(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_1f(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_20(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_21(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_22(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_23(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_24(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_25(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_26(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_27(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_28(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_29(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_2a(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_2f(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_60(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_61(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_62(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_63(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_64(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_65(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_70(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_8e(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_90(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_91(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_92(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_93(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_94(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_9f(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_a0(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_a1(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_a2(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_a3(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_a4(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_a5(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_a6(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_a7(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_a8(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_a9(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_aa(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_ab(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_ac(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_b0(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_b1(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_b2(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_b3(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_b4(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_b5(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_b6(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_b7(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_b8(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_b9(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_ba(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_bb(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_bc(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_bd(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_be(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_bf(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_c0(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_c1(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_c2(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_c3(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_c4(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_c5(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_c6(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_c7(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_c8(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_c9(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_ca(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_cb(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_cc(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_cd(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_ce(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_cf(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_d0(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_d1(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_d2(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_d3(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_d4(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_d5(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_d6(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_d7(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_d8(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_d9(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_da(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_db(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_dc(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_dd(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_de(SpiRegDriver *self, uint32_t val);
void spi_reg_driver_write_reg_df(SpiRegDriver *self, uint32_t val);

/* Low-level SPI transaction & GPIO helpers */
void spi_reg_driver_begin_spi(SpiRegDriver *self, int mode);
void spi_reg_driver_end_spi(SpiRegDriver *self);
void spi_reg_driver_write_reg(SpiRegDriver *self, uint8_t reg_addr, uint8_t value, int shadow_idx);
void spi_reg_driver_cs_high(SpiRegDriver *self);
void spi_reg_driver_cs_low(SpiRegDriver *self);
void spi_reg_driver_cs_set_input(SpiRegDriver *self);
void spi_reg_driver_cs_set_output(SpiRegDriver *self);
void spi_reg_driver_rst_high(SpiRegDriver *self);
void spi_reg_driver_rst_low(SpiRegDriver *self);
void spi_reg_driver_rst_set_input(SpiRegDriver *self);
void spi_reg_driver_rst_set_output(SpiRegDriver *self);
void spi_reg_driver_write_reg_burst(SpiRegDriver *self, const uint8_t *addrs, const uint8_t *vals, int count);

/* NorFlashIrqBase (cls_105a13c8) vtable stubs */
uint32_t nor_flash_irq_base_vslot2_ok(void);
uint32_t nor_flash_irq_base_vslot3_ok(void);
uint32_t nor_flash_irq_base_vslot4_noop(uint32_t self_raw);

#endif /* K10D_SPI_REG_DRIVER_H */
