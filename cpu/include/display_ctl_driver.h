#ifndef K10D_DISPLAY_CTL_DRIVER_H
#define K10D_DISPLAY_CTL_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

/*
 * DisplayCtlConfig (0x0c bytes) — parameter block passed to
 * display_ctl_driver_new() by DisplayCtlSubsysMgr (reg_ctrl0 = 0x5c001000,
 * reg_ctrl1 = 0x5c001004, service_id = 0xa5).
 */
typedef struct DisplayCtlConfig {
    volatile uint16_t *reg_ctrl0;  /* +0x00: first 16-bit display control MMIO reg */
    volatile uint16_t *reg_ctrl1;  /* +0x04: second 16-bit display control MMIO reg */
    int32_t            service_id; /* +0x08: ServiceRegistry ID (0xa5) */
} DisplayCtlConfig;

_Static_assert(sizeof(DisplayCtlConfig) == 0x0c, "DisplayCtlConfig size");
_Static_assert(offsetof(DisplayCtlConfig, reg_ctrl0)  == 0x00, "DisplayCtlConfig.reg_ctrl0");
_Static_assert(offsetof(DisplayCtlConfig, reg_ctrl1)  == 0x04, "DisplayCtlConfig.reg_ctrl1");
_Static_assert(offsetof(DisplayCtlConfig, service_id) == 0x08, "DisplayCtlConfig.service_id");

/*
 * DisplayCtlDriver (cls_105a0df8, 0x18 bytes) — inherits IrqSourceDriverBase
 * (+0x00..+0x0f, primary vtable 0x105a0df8, secondary vtable 0x105a0e20) and
 * owns two 16-bit display control MMIO register pointers (+0x10, +0x14).
 */
typedef struct DisplayCtlDriver {
    IrqSourceDriverBase base;      /* +0x00..+0x0f */
    volatile uint16_t  *reg_ctrl0; /* +0x10: 0x5c001000 */
    volatile uint16_t  *reg_ctrl1; /* +0x14: 0x5c001004 */
} DisplayCtlDriver;

_Static_assert(sizeof(DisplayCtlDriver) == 0x18, "DisplayCtlDriver size");
_Static_assert(offsetof(DisplayCtlDriver, base)      == 0x00, "DisplayCtlDriver.base");
_Static_assert(offsetof(DisplayCtlDriver, reg_ctrl0) == 0x10, "DisplayCtlDriver.reg_ctrl0");
_Static_assert(offsetof(DisplayCtlDriver, reg_ctrl1) == 0x14, "DisplayCtlDriver.reg_ctrl1");

DisplayCtlDriver *display_ctl_driver_new(DisplayCtlDriver *self, const DisplayCtlConfig *cfg);
void              display_ctl_driver_delete(DisplayCtlDriver *self, uint32_t flags);
uint32_t          display_ctl_driver_init(void);
uint32_t          display_ctl_driver_start(DisplayCtlDriver *self);
uint32_t          display_ctl_driver_stop_noop(uint32_t self_raw);
void              display_ctl_driver_clear_regs(DisplayCtlDriver *self);

void              display_ctl_config_new(DisplayCtlConfig *cfg);
void              display_ctl_config_delete(DisplayCtlConfig *cfg, uint32_t flags);

#endif /* K10D_DISPLAY_CTL_DRIVER_H */
