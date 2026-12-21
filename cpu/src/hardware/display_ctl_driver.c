/*
 * DisplayCtlDriver (cls_105a0df8, 0x18 bytes) + DisplayCtlConfig (0x0c bytes).
 * Consolidated from cpu/src/126_companion_spi_driver/ (8 functions).
 */
#include "display_ctl_driver.h"
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* @k10d cls_105a0df8_new @ 0x10442d42
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105a0df8; returns param_1)
 * unit: hardware
 * purpose:
 *   Constructor of DisplayCtlDriver (cls_105a0df8, 0x18 bytes): allocates when
 *   NULL, initializes IrqSourceDriverBase, installs primary/secondary vtables,
 *   copies MMIO register pointers from cfg, and registers service_id.
 * @end */
DisplayCtlDriver *display_ctl_driver_new(DisplayCtlDriver *self, const DisplayCtlConfig *cfg)
{
    if ((self != (DisplayCtlDriver *)0) ||
        (self = (DisplayCtlDriver *)heap_alloc((void *)sizeof(DisplayCtlDriver)),
         self != (DisplayCtlDriver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable = 0x105a0df8U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a0e20U/*ROM*/;
        self->reg_ctrl0 = cfg->reg_ctrl0;
        self->reg_ctrl1 = cfg->reg_ctrl1;
        irq_source_driver_base_register_service(&self->base, cfg->service_id);
    }
    return self;
}

/* @k10d cls_105a0df8_delete @ 0x10442da0
 * name: verified (structural evidence: stores vtable 0x105a0df8 to *this; heap_free(this) under (param_2 & 1))
 * unit: hardware
 * purpose:
 *   Deleting destructor of DisplayCtlDriver (cls_105a0df8).
 * @end */
void display_ctl_driver_delete(DisplayCtlDriver *self, uint32_t flags)
{
    if (self != (DisplayCtlDriver *)0) {
        self->base.base.vtable = 0x105a0df8U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a0e20U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d return_true_stub_10442de2 @ 0x10442de2
 * name: verified (DisplayCtlDriver vslot[2] init stub, returns 1)
 * unit: hardware
 * @end */
uint32_t display_ctl_driver_init(void)
{
    return 1U;
}

/* @k10d call_helper_and_return_one_10442de6 @ 0x10442de6
 * name: verified (DisplayCtlDriver vslot[3] start: clears both display-control MMIO regs and returns 1)
 * unit: hardware
 * @end */
uint32_t display_ctl_driver_start(DisplayCtlDriver *self)
{
    display_ctl_driver_clear_regs(self);
    return 1U;
}

/* @k10d empty_stub_10442df0 @ 0x10442df0
 * name: verified (DisplayCtlDriver stop no-op bare ret)
 * unit: hardware
 * @end */
uint32_t display_ctl_driver_stop_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged */
    return self_raw;
}

/* @k10d clear_two_word_fields_10442df2 @ 0x10442df2
 * name: verified (DisplayCtlDriver: zeroes both 16-bit display-control MMIO regs at +0x10 and +0x14)
 * unit: hardware
 * @end */
void display_ctl_driver_clear_regs(DisplayCtlDriver *self)
{
    *self->reg_ctrl0 = 0U;
    *self->reg_ctrl1 = 0U;
}

/* @k10d alloc_and_zero_small_struct_10442e8e @ 0x10442e8e
 * name: verified (DisplayCtlConfig constructor: allocates 0x0c bytes when NULL and zeroes all 3 words)
 * unit: hardware
 * @end */
void display_ctl_config_new(DisplayCtlConfig *cfg)
{
    if ((cfg != (DisplayCtlConfig *)0) ||
        (cfg = (DisplayCtlConfig *)heap_alloc((void *)sizeof(DisplayCtlConfig)),
         cfg != (DisplayCtlConfig *)0)) {
        cfg->reg_ctrl0 = (volatile uint16_t *)0;
        cfg->reg_ctrl1 = (volatile uint16_t *)0;
        cfg->service_id = 0;
    }
}

/* @k10d free_heap_block_if_flagged_10442eb4 @ 0x10442eb4
 * name: verified (DisplayCtlConfig deleting destructor: frees cfg when flags & 1)
 * unit: hardware
 * @end */
void display_ctl_config_delete(DisplayCtlConfig *cfg, uint32_t flags)
{
    if ((cfg != (DisplayCtlConfig *)0) && ((flags & 1U) != 0U)) {
        heap_free((void *)cfg);
    }
}
