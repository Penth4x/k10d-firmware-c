/* ---------------------------------------------------------------------------
 * gpio_pin_driver.h — GpioPinDriver (cls_105a023c, 0x30 B) + GpioPinConfig (0x20 B)
 *
 * MB91302/FR30 hardware GPIO pin driver (119 instances managed by GpioPortSubsysMgr).
 * Wraps per-pin PDR/DDR/PFR MMIO byte registers with write-only DDR/PFR shadow
 * registers and optional per-bank RtosMutex locking.
 * --------------------------------------------------------------------------- */
#ifndef K10D_GPIO_PIN_DRIVER_H
#define K10D_GPIO_PIN_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "irq_driver_base.h"

typedef struct GpioPinConfig {
    volatile uint8_t *pdr_reg;    /* +0x00: PDR MMIO byte register (0x50000100+port) */
    volatile uint8_t *ddr_reg;    /* +0x04: DDR MMIO byte register (0x50000200+port) */
    volatile uint8_t *pfr_reg;    /* +0x08: PFR MMIO byte register (0x50000300+port, or NULL) */
    uint8_t           bit_mask;   /* +0x0c: 1 << bit_index */
    uint8_t           _pad[3];    /* +0x0d..+0x0f */
    uint32_t          service_id; /* +0x10: ServiceRegistry ID */
    cls_105a2be0     *lock;       /* +0x14: optional per-bank RTOS mutex */
    uint8_t          *ddr_shadow; /* +0x18: DDR shadow byte pointer */
    uint8_t          *pfr_shadow; /* +0x1c: PFR shadow byte pointer */
} GpioPinConfig;
_Static_assert(sizeof(GpioPinConfig) == 0x20, "GpioPinConfig size");
_Static_assert(offsetof(GpioPinConfig, bit_mask) == 0x0c, "GpioPinConfig.bit_mask");
_Static_assert(offsetof(GpioPinConfig, service_id) == 0x10, "GpioPinConfig.service_id");
_Static_assert(offsetof(GpioPinConfig, lock) == 0x14, "GpioPinConfig.lock");
_Static_assert(offsetof(GpioPinConfig, ddr_shadow) == 0x18, "GpioPinConfig.ddr_shadow");
_Static_assert(offsetof(GpioPinConfig, pfr_shadow) == 0x1c, "GpioPinConfig.pfr_shadow");

typedef struct GpioPinDriver {
    IrqSourceDriverBase base;         /* +0x00..+0x0f: vtable 0x105a023c, secondary 0x105a0264 */
    volatile uint8_t   *pdr_reg;      /* +0x10: PDR register */
    volatile uint8_t   *ddr_reg;      /* +0x14: DDR register */
    volatile uint8_t   *pfr_reg;      /* +0x18: PFR register (or &pfr_fallback if port has no PFR) */
    uint8_t             bit_mask;     /* +0x1c: pin bit mask (byte-wide; preserves B-12 fix!) */
    uint8_t             _pad1[3];     /* +0x1d..+0x1f */
    cls_105a2be0       *lock;         /* +0x20: optional bank mutex guarding RMW */
    uint8_t            *ddr_shadow;   /* +0x24: write-only DDR shadow byte */
    uint8_t            *pfr_shadow;   /* +0x28: write-only PFR shadow byte */
    uint8_t             pfr_fallback; /* +0x2c: dummy sink byte when port lacks PFR */
    uint8_t             _pad2[3];     /* +0x2d..+0x2f */
} GpioPinDriver;
_Static_assert(sizeof(GpioPinDriver) == 0x30, "GpioPinDriver size");
_Static_assert(offsetof(GpioPinDriver, pdr_reg) == 0x10, "GpioPinDriver.pdr_reg");
_Static_assert(offsetof(GpioPinDriver, ddr_reg) == 0x14, "GpioPinDriver.ddr_reg");
_Static_assert(offsetof(GpioPinDriver, pfr_reg) == 0x18, "GpioPinDriver.pfr_reg");
_Static_assert(offsetof(GpioPinDriver, bit_mask) == 0x1c, "GpioPinDriver.bit_mask");
_Static_assert(offsetof(GpioPinDriver, lock) == 0x20, "GpioPinDriver.lock");
_Static_assert(offsetof(GpioPinDriver, ddr_shadow) == 0x24, "GpioPinDriver.ddr_shadow");
_Static_assert(offsetof(GpioPinDriver, pfr_shadow) == 0x28, "GpioPinDriver.pfr_shadow");
_Static_assert(offsetof(GpioPinDriver, pfr_fallback) == 0x2c, "GpioPinDriver.pfr_fallback");

GpioPinDriver *gpio_pin_driver_new(GpioPinDriver *self, const GpioPinConfig *cfg);
void           gpio_pin_driver_delete(GpioPinDriver *self, uint32_t flags);
uint32_t       gpio_pin_driver_init(void);
bool           gpio_pin_driver_is_valid(const GpioPinDriver *self);
uint32_t       gpio_pin_driver_stop_noop(uint32_t arg);
void           gpio_pin_driver_write_data(GpioPinDriver *self, int level);
void           gpio_pin_driver_clear_data(GpioPinDriver *self);
void           gpio_pin_driver_set_data(GpioPinDriver *self);
bool           gpio_pin_driver_is_low(const GpioPinDriver *self);
bool           gpio_pin_driver_is_high(const GpioPinDriver *self);
void           gpio_pin_driver_write_dir(GpioPinDriver *self, int is_output);
void           gpio_pin_driver_set_input(GpioPinDriver *self);
void           gpio_pin_driver_set_output(GpioPinDriver *self);
void           gpio_pin_driver_write_func(GpioPinDriver *self, int is_periph);
void           gpio_pin_driver_set_gpio_mode(GpioPinDriver *self);
void           gpio_pin_driver_set_periph_mode(GpioPinDriver *self);

void           gpio_pin_config_new(GpioPinConfig *cfg);
void           gpio_pin_config_delete(GpioPinConfig *cfg, uint32_t flags);

#endif /* K10D_GPIO_PIN_DRIVER_H */
