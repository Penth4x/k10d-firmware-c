/* ---------------------------------------------------------------------------
 * ext_irq_pin_driver.h — ExtIrqPinDriver (cls_105a0828, 0x12c B, 32 methods)
 *
 * Fujitsu FR External Interrupt (EINT0..11) + backing GPIO pin driver
 * (ELVR=0x42/0x3a, ENIR=0x41/0x39, EIRR=0x40/0x38) created by IrqMuxSubsysMgr.
 * Inherits IrqMuxDriverBase (+0x000, vtables 0x105a0828 / 0x105a08b8).
 * --------------------------------------------------------------------------- */
#ifndef K10D_EXT_IRQ_PIN_DRIVER_H
#define K10D_EXT_IRQ_PIN_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"
#include "gpio_pin_driver.h"
#include "rtos_mutex.h"

typedef struct ExtIrqPinConfig {
    GpioPinDriver    *pin;        /* +0x00: optional backing GPIO pin driver */
    volatile uint16_t *elvr_reg;  /* +0x04: External Level/Edge Register (0x42/0x3a) */
    volatile uint8_t  *enir_reg;  /* +0x08: External IRQ Enable Register (0x41/0x39) */
    volatile uint8_t  *eirr_reg;  /* +0x0c: External IRQ Request Register (0x40/0x38) */
    uint32_t           bit_index; /* +0x10: channel bit index within register (0..7) */
    uint32_t           service_id;/* +0x14: ServiceRegistry ID (0x00..0x0b) */
    uint32_t           irq_num;   /* +0x18: INTC IRQ vector number */
    RtosMutex         *lock;      /* +0x1c: mutex protecting ELVR/ENIR RMW */
} ExtIrqPinConfig;

_Static_assert(sizeof(ExtIrqPinConfig)                  == 0x20, "ExtIrqPinConfig size");
_Static_assert(offsetof(ExtIrqPinConfig, pin)           == 0x00, "ExtIrqPinConfig.pin");
_Static_assert(offsetof(ExtIrqPinConfig, elvr_reg)      == 0x04, "ExtIrqPinConfig.elvr_reg");
_Static_assert(offsetof(ExtIrqPinConfig, enir_reg)      == 0x08, "ExtIrqPinConfig.enir_reg");
_Static_assert(offsetof(ExtIrqPinConfig, eirr_reg)      == 0x0c, "ExtIrqPinConfig.eirr_reg");
_Static_assert(offsetof(ExtIrqPinConfig, bit_index)     == 0x10, "ExtIrqPinConfig.bit_index");
_Static_assert(offsetof(ExtIrqPinConfig, service_id)    == 0x14, "ExtIrqPinConfig.service_id");
_Static_assert(offsetof(ExtIrqPinConfig, irq_num)       == 0x18, "ExtIrqPinConfig.irq_num");
_Static_assert(offsetof(ExtIrqPinConfig, lock)          == 0x1c, "ExtIrqPinConfig.lock");

typedef struct ExtIrqPinDriver {
    IrqMuxDriverBase   base;       /* +0x000..+0x10b: ServiceBase + IrqDispatcher */
    GpioPinDriver     *pin;        /* +0x10c: optional backing GPIO pin driver */
    volatile uint16_t *elvr_reg;   /* +0x110: ELVR 16-bit trigger-mode reg */
    volatile uint8_t  *enir_reg;   /* +0x114: ENIR 8-bit enable reg */
    volatile uint8_t  *eirr_reg;   /* +0x118: EIRR 8-bit pending/clear reg */
    uint32_t           bit_index;  /* +0x11c: channel bit index */
    uint32_t           elvr_shift; /* +0x120: bit_index * 2 (shift in ELVR) */
    uint16_t           elvr_mask;  /* +0x124: 3 << (elvr_shift & 0xf) */
    uint8_t            enir_mask;  /* +0x126: 1 << (bit_index & 0xf) */
    uint8_t            eirr_mask;  /* +0x127: 1 << (bit_index & 0xf) */
    RtosMutex         *lock;       /* +0x128: mutex protecting ELVR/ENIR RMW */
} ExtIrqPinDriver;

_Static_assert(sizeof(ExtIrqPinDriver)                   == 0x12c, "ExtIrqPinDriver size");
_Static_assert(offsetof(ExtIrqPinDriver, base)           == 0x000, "ExtIrqPinDriver.base");
_Static_assert(offsetof(ExtIrqPinDriver, pin)            == 0x10c, "ExtIrqPinDriver.pin");
_Static_assert(offsetof(ExtIrqPinDriver, elvr_reg)       == 0x110, "ExtIrqPinDriver.elvr_reg");
_Static_assert(offsetof(ExtIrqPinDriver, enir_reg)       == 0x114, "ExtIrqPinDriver.enir_reg");
_Static_assert(offsetof(ExtIrqPinDriver, eirr_reg)       == 0x118, "ExtIrqPinDriver.eirr_reg");
_Static_assert(offsetof(ExtIrqPinDriver, bit_index)      == 0x11c, "ExtIrqPinDriver.bit_index");
_Static_assert(offsetof(ExtIrqPinDriver, elvr_shift)     == 0x120, "ExtIrqPinDriver.elvr_shift");
_Static_assert(offsetof(ExtIrqPinDriver, elvr_mask)      == 0x124, "ExtIrqPinDriver.elvr_mask");
_Static_assert(offsetof(ExtIrqPinDriver, enir_mask)      == 0x126, "ExtIrqPinDriver.enir_mask");
_Static_assert(offsetof(ExtIrqPinDriver, eirr_mask)      == 0x127, "ExtIrqPinDriver.eirr_mask");
_Static_assert(offsetof(ExtIrqPinDriver, lock)           == 0x128, "ExtIrqPinDriver.lock");

ExtIrqPinDriver *ext_irq_pin_driver_new(ExtIrqPinDriver *self, const ExtIrqPinConfig *cfg);
void             ext_irq_pin_driver_delete(ExtIrqPinDriver *self, uint32_t flags);
uint32_t         ext_irq_pin_driver_init(void);
uint32_t         ext_irq_pin_driver_start(void);
uint32_t         ext_irq_pin_driver_stop_noop(uint32_t arg);
void             ext_irq_pin_driver_on_irq(ExtIrqPinDriver *self, uint32_t irq_num, uint32_t irq_arg);

void             ext_irq_pin_driver_set_trigger(ExtIrqPinDriver *self, int mode);
void             ext_irq_pin_driver_set_trigger_low(ExtIrqPinDriver *self);
void             ext_irq_pin_driver_set_trigger_high(ExtIrqPinDriver *self);
void             ext_irq_pin_driver_set_trigger_rising(ExtIrqPinDriver *self);
void             ext_irq_pin_driver_set_trigger_falling(ExtIrqPinDriver *self);
uint32_t         ext_irq_pin_driver_get_trigger(const ExtIrqPinDriver *self);

void             ext_irq_pin_driver_disable_irq(ExtIrqPinDriver *self);
void             ext_irq_pin_driver_enable_irq(ExtIrqPinDriver *self, int clear_pending);
void             ext_irq_pin_driver_set_trigger_and_enable(ExtIrqPinDriver *self, uint32_t mode, int clear_pending);
bool             ext_irq_pin_driver_is_irq_enabled(const ExtIrqPinDriver *self);
void             ext_irq_pin_driver_clear_pending(ExtIrqPinDriver *self);
bool             ext_irq_pin_driver_is_pending(const ExtIrqPinDriver *self);

void             ext_irq_pin_driver_pin_clear_data(ExtIrqPinDriver *self);
void             ext_irq_pin_driver_pin_set_data(ExtIrqPinDriver *self);
void             ext_irq_pin_driver_pin_set_input(ExtIrqPinDriver *self);
void             ext_irq_pin_driver_pin_set_output(ExtIrqPinDriver *self);
bool             ext_irq_pin_driver_pin_is_low(const ExtIrqPinDriver *self);
bool             ext_irq_pin_driver_pin_is_high(const ExtIrqPinDriver *self);

void             ext_irq_pin_driver_lock(ExtIrqPinDriver *self);
void             ext_irq_pin_driver_unlock(ExtIrqPinDriver *self);
void             ext_irq_pin_driver_update_elvr(ExtIrqPinDriver *self, uint16_t value, uint16_t mask);
uint16_t         ext_irq_pin_driver_read_elvr(const ExtIrqPinDriver *self);
void             ext_irq_pin_driver_update_enir(ExtIrqPinDriver *self, uint8_t value, uint8_t mask);
uint8_t          ext_irq_pin_driver_read_enir(const ExtIrqPinDriver *self);

void             ext_irq_pin_config_new(ExtIrqPinConfig *cfg);
void             ext_irq_pin_config_delete(ExtIrqPinConfig *cfg, uint32_t flags);

#endif /* K10D_EXT_IRQ_PIN_DRIVER_H */
