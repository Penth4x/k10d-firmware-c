/* Target #136 Phase B: ImagingIrqMuxDrivers (cls_105a0774/07cc/0978, 19 functions).
 * 0x1043cfa0..0x1043e94e.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "imaging_irq_mux_drivers.h"

/* @k10d imaging_irq_mux49_new @ 0x1043cfa0
 * name: verified (ImagingIrqMux49Driver ctor: heap_alloc(0x10c) when NULL; vtables 0x105a0774 / 0x105a07a4)
 * unit: hardware
 * @end */
ImagingIrqMux49Driver *imaging_irq_mux49_new(ImagingIrqMux49Driver *self)
{
    if ((self != (ImagingIrqMux49Driver *)0) ||
        (self = (ImagingIrqMux49Driver *)heap_alloc((void *)sizeof(ImagingIrqMux49Driver)),
         self != (ImagingIrqMux49Driver *)0)) {
        irq_mux_driver_base_new(&self->base);
        self->base.base.vtable    = 0x105a0774U/*ROM*/;
        self->base.irq_mux.vtable = 0x105a07a4U/*ROM*/;
    }
    return self;
}

/* @k10d imaging_irq_mux49_delete @ 0x1043cfe2
 * name: verified (ImagingIrqMux49Driver deleting dtor: resets vtables 0x105a0774 / 0x105a07a4)
 * unit: hardware
 * @end */
void imaging_irq_mux49_delete(ImagingIrqMux49Driver *self, uint32_t flags)
{
    if (self != (ImagingIrqMux49Driver *)0) {
        self->base.base.vtable    = 0x105a0774U/*ROM*/;
        self->base.irq_mux.vtable = 0x105a07a4U/*ROM*/;
        irq_mux_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d imaging_irq_mux49_isr @ 0x1043d024
 * name: verified (ImagingIrqMux49Driver ISR for IRQ 0x23: dispatches sub-IRQs 0x45..0x49)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux49_isr(ImagingIrqMux49Driver *self, int irq_num)
{
    uint16_t reg_a;
    uint16_t reg_b;
    uint8_t  st;
    uint32_t ret;
    uint32_t pending;

    st = bRam5c006007;
    if (irq_num == 0x23) {
        ret = 0U;
        pending = (_DAT_6b000010 ^ 0xffffffffU) & uRam6b000030;
        if ((pending & 0x01000000U) != 0U) {
            if ((bRam5c006007 & 0x50U) == 0x50U) {
                ret = imaging_irq_mux49_dispatch(self, 0x45, 0U);
            }
            if ((st & 0x28U) == 0x28U) {
                ret = imaging_irq_mux49_dispatch(self, 0x45, 0U);
            }
            if ((st & 0x24U) == 0x24U) {
                ret = imaging_irq_mux49_dispatch(self, 0x45, 0U);
            }
        }
        st = bRam5c006017;
        if ((pending & 0x02000000U) != 0U) {
            if ((bRam5c006017 & 0x50U) == 0x50U) {
                ret = imaging_irq_mux49_dispatch(self, 0x46, 0U);
            }
            if ((st & 0x28U) == 0x28U) {
                ret = imaging_irq_mux49_dispatch(self, 0x46, 0U);
            }
            if ((st & 0x24U) == 0x24U) {
                ret = imaging_irq_mux49_dispatch(self, 0x46, 0U);
            }
        }
        st = bRam5c005000;
        if ((pending & 0x04000000U) != 0U) {
            if ((bRam5c005000 & 0x03U) == 0x03U) {
                ret = imaging_irq_mux49_dispatch(self, 0x47, 0U);
            }
            if ((st & 0xc0U) == 0xc0U) {
                ret = imaging_irq_mux49_dispatch(self, 0x47, 0U);
            }
        }
        reg_a = uRam5c009000;
        if ((pending & 0x08000000U) != 0U) {
            if ((uRam5c009000 & 0x0aU) == 0x0aU) {
                ret = imaging_irq_mux49_dispatch(self, 0x48, 0U);
            }
            if ((reg_a & 0x05U) == 0x05U) {
                ret = imaging_irq_mux49_dispatch(self, 0x48, 0U);
            }
        }
        reg_b = uRam5c000004;
        reg_a = uRam5c000002;
        if ((pending & 0x10000000U/*ROM*/) != 0U) {
            if (((uRam5c000002 & 0x1000U) != 0U) && ((uRam5c000004 & 0x0008U) != 0U)) {
                ret = imaging_irq_mux49_dispatch(self, 0x49, 0U);
            }
            if (((reg_a & 0x0800U) != 0U) && ((reg_b & 0x0004U) != 0U)) {
                ret = imaging_irq_mux49_dispatch(self, 0x49, 0U);
            }
            if (((reg_a & 0x0400U) != 0U) && ((reg_b & 0x0002U) != 0U)) {
                ret = imaging_irq_mux49_dispatch(self, 0x49, 0U);
            }
        }
    } else {
        ret = 0U;
    }
    return ret;
}

/* @k10d imaging_irq_mux49_dispatch @ 0x1043d1a0
 * name: verified (ImagingIrqMux49Driver: broadcast event_id to matching listeners in IrqDispatcher)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux49_dispatch(ImagingIrqMux49Driver *self, int event_id, uint32_t arg)
{
    int *listener;
    uint32_t ret = 0U;
    int offset = 0;
    int rows = 7;

    do {
        if (((int)(uintptr_t)self->base.irq_mux.contexts[offset + 0] == event_id) &&
            (listener = (int *)self->base.irq_mux.listeners[offset + 0], listener != (int *)0)) {
            ret = (((vtbl_entry *)(*listener))[2].fn)(
                (int)((vtbl_entry *)(*listener))[2].adj + (int)listener, event_id, arg);
        }
        if (((int)(uintptr_t)self->base.irq_mux.contexts[offset + 1] == event_id) &&
            (listener = (int *)self->base.irq_mux.listeners[offset + 1], listener != (int *)0)) {
            ret = (((vtbl_entry *)(*listener))[2].fn)(
                (int)((vtbl_entry *)(*listener))[2].adj + (int)listener, event_id, arg);
        }
        if (((int)(uintptr_t)self->base.irq_mux.contexts[offset + 2] == event_id) &&
            (listener = (int *)self->base.irq_mux.listeners[offset + 2], listener != (int *)0)) {
            ret = (((vtbl_entry *)(*listener))[2].fn)(
                (int)((vtbl_entry *)(*listener))[2].adj + (int)listener, event_id, arg);
        }
        if (((int)(uintptr_t)self->base.irq_mux.contexts[offset + 3] == event_id) &&
            (listener = (int *)self->base.irq_mux.listeners[offset + 3], listener != (int *)0)) {
            ret = (((vtbl_entry *)(*listener))[2].fn)(
                (int)((vtbl_entry *)(*listener))[2].adj + (int)listener, event_id, arg);
        }
        rows--;
        offset += 4;
    } while (-1 < rows);
    return ret;
}

/* @k10d imaging_irq_mux48_new @ 0x1043d272
 * name: verified (ImagingIrqMux48Driver ctor: heap_alloc(0x10c) when NULL; vtables 0x105a07cc / 0x105a07fc)
 * unit: hardware
 * @end */
ImagingIrqMux48Driver *imaging_irq_mux48_new(ImagingIrqMux48Driver *self)
{
    if ((self != (ImagingIrqMux48Driver *)0) ||
        (self = (ImagingIrqMux48Driver *)heap_alloc((void *)sizeof(ImagingIrqMux48Driver)),
         self != (ImagingIrqMux48Driver *)0)) {
        irq_mux_driver_base_new(&self->base);
        self->base.base.vtable    = 0x105a07ccU/*ROM*/;
        self->base.irq_mux.vtable = 0x105a07fcU/*ROM*/;
    }
    return self;
}

/* @k10d imaging_irq_mux48_delete @ 0x1043d2b4
 * name: verified (ImagingIrqMux48Driver deleting dtor: resets vtables 0x105a07cc / 0x105a07fc)
 * unit: hardware
 * @end */
void imaging_irq_mux48_delete(ImagingIrqMux48Driver *self, uint32_t flags)
{
    if (self != (ImagingIrqMux48Driver *)0) {
        self->base.base.vtable    = 0x105a07ccU/*ROM*/;
        self->base.irq_mux.vtable = 0x105a07fcU/*ROM*/;
        irq_mux_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d imaging_irq_mux48_vslot2_ok @ 0x1043d2f6
 * name: verified (ImagingIrqMux48Driver vslot[2] stub returning 1)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux48_vslot2_ok(void)
{
    return 1U;
}

/* @k10d imaging_irq_mux48_vslot3_ok @ 0x1043d2fa
 * name: verified (ImagingIrqMux48Driver vslot[3] stub returning 1)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux48_vslot3_ok(void)
{
    return 1U;
}

/* @k10d imaging_irq_mux48_vslot4_noop @ 0x1043d2fe
 * name: verified (ImagingIrqMux48Driver vslot[4] bare-ret no-op)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux48_vslot4_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d imaging_irq_mux48_isr @ 0x1043d300
 * name: verified (ImagingIrqMux48Driver ISR for IRQ 0x20 / vec 48: dispatches sub-IRQs 0x3e, 0x3f)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux48_isr(ImagingIrqMux48Driver *self, int irq_num, uint32_t arg)
{
    uint32_t status = uRam6b000024;
    uint32_t ret = 0U;

    if (irq_num == 0x20) {
        if ((uRam6b000024 & 0x01000000U) != 0U) {
            ret = imaging_irq_mux48_dispatch(self, 0x3e, arg);
        }
        if ((status & 0x02000000U) != 0U) {
            ret = imaging_irq_mux48_dispatch(self, 0x3f, arg);
        }
    }
    return ret;
}

/* @k10d imaging_irq_mux48_unmask_sd_irq @ 0x1043d39e
 * name: verified (ImagingIrqMux48Driver: clears mask bit 25 (0x02000000) in _DAT_6b000004 for SD IRQ)
 * unit: hardware
 * @end */
void imaging_irq_mux48_unmask_sd_irq(uint32_t self_raw)
{
    (void)self_raw;
    _DAT_6b000004 = _DAT_6b000004 & 0xfdffffffU;
}

/* @k10d imaging_irq_mux48_dispatch @ 0x1043d3fa
 * name: verified (ImagingIrqMux48Driver: broadcast event_id to matching listeners in IrqDispatcher)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux48_dispatch(ImagingIrqMux48Driver *self, int event_id, uint32_t arg)
{
    int *listener;
    uint32_t ret = 0U;
    int offset = 0;
    int rows = 7;

    do {
        if (((int)(uintptr_t)self->base.irq_mux.contexts[offset + 0] == event_id) &&
            (listener = (int *)self->base.irq_mux.listeners[offset + 0], listener != (int *)0)) {
            ret = (((vtbl_entry *)(*listener))[2].fn)(
                (int)((vtbl_entry *)(*listener))[2].adj + (int)listener, event_id, arg);
        }
        if (((int)(uintptr_t)self->base.irq_mux.contexts[offset + 1] == event_id) &&
            (listener = (int *)self->base.irq_mux.listeners[offset + 1], listener != (int *)0)) {
            ret = (((vtbl_entry *)(*listener))[2].fn)(
                (int)((vtbl_entry *)(*listener))[2].adj + (int)listener, event_id, arg);
        }
        if (((int)(uintptr_t)self->base.irq_mux.contexts[offset + 2] == event_id) &&
            (listener = (int *)self->base.irq_mux.listeners[offset + 2], listener != (int *)0)) {
            ret = (((vtbl_entry *)(*listener))[2].fn)(
                (int)((vtbl_entry *)(*listener))[2].adj + (int)listener, event_id, arg);
        }
        if (((int)(uintptr_t)self->base.irq_mux.contexts[offset + 3] == event_id) &&
            (listener = (int *)self->base.irq_mux.listeners[offset + 3], listener != (int *)0)) {
            ret = (((vtbl_entry *)(*listener))[2].fn)(
                (int)((vtbl_entry *)(*listener))[2].adj + (int)listener, event_id, arg);
        }
        rows--;
        offset += 4;
    } while (-1 < rows);
    return ret;
}

/* @k10d imaging_irq_mux50_vslot2_ok @ 0x1043e82a
 * name: verified (ImagingIrqMux50Driver vslot[2] stub returning 1)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux50_vslot2_ok(void)
{
    return 1U;
}

/* @k10d imaging_irq_mux50_vslot3_ok @ 0x1043e82e
 * name: verified (ImagingIrqMux50Driver vslot[3] stub returning 1)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux50_vslot3_ok(void)
{
    return 1U;
}

/* @k10d imaging_irq_mux50_vslot4_noop @ 0x1043e832
 * name: verified (ImagingIrqMux50Driver vslot[4] bare-ret no-op)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux50_vslot4_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d imaging_irq_mux50_new @ 0x1043e834
 * name: verified (ImagingIrqMux50Driver ctor: heap_alloc(0x10c) when NULL; vtables 0x105a0978 / 0x105a09a8)
 * unit: hardware
 * @end */
ImagingIrqMux50Driver *imaging_irq_mux50_new(ImagingIrqMux50Driver *self)
{
    if ((self != (ImagingIrqMux50Driver *)0) ||
        (self = (ImagingIrqMux50Driver *)heap_alloc((void *)sizeof(ImagingIrqMux50Driver)),
         self != (ImagingIrqMux50Driver *)0)) {
        irq_mux_driver_base_new(&self->base);
        self->base.base.vtable    = 0x105a0978U/*ROM*/;
        self->base.irq_mux.vtable = 0x105a09a8U/*ROM*/;
    }
    return self;
}

/* @k10d imaging_irq_mux50_delete @ 0x1043e876
 * name: verified (ImagingIrqMux50Driver deleting dtor: resets vtables 0x105a0978 / 0x105a09a8)
 * unit: hardware
 * @end */
void imaging_irq_mux50_delete(ImagingIrqMux50Driver *self, uint32_t flags)
{
    if (self != (ImagingIrqMux50Driver *)0) {
        self->base.base.vtable    = 0x105a0978U/*ROM*/;
        self->base.irq_mux.vtable = 0x105a09a8U/*ROM*/;
        irq_mux_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d imaging_irq_mux50_isr @ 0x1043e8b8
 * name: verified (ImagingIrqMux50Driver ISR for IRQ 0x22 / vec 50: dispatches sub-IRQs 0x41..0x43)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux50_isr(ImagingIrqMux50Driver *self, int irq_num)
{
    uint32_t ret = 0U;
    uint32_t pending;

    if (irq_num == 0x22) {
        pending = (_DAT_6b00000c ^ 0xffffffffU) & uRam6b00002c;
        if (((pending & 0x01000000U) != 0U) && ((uRam5c004000 & 0x1800U) == 0x1800U)) {
            ret = imaging_irq_mux50_dispatch(self, 0x41, 0U);
        }
        if (((pending & 0x02000000U) != 0U) && ((uRam5c004020 & 0x1800U) == 0x1800U)) {
            ret = imaging_irq_mux50_dispatch(self, 0x42, 0U);
        }
        if (((pending & 0x04000000U) != 0U) && ((uRam5c004040 & 0x1800U) == 0x1800U)) {
            ret = imaging_irq_mux50_dispatch(self, 0x43, 0U);
        }
    }
    return ret;
}

/* @k10d imaging_irq_mux50_dispatch @ 0x1043e94e
 * name: verified (ImagingIrqMux50Driver: broadcast event_id to matching listeners in IrqDispatcher)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux50_dispatch(ImagingIrqMux50Driver *self, int event_id, uint32_t arg)
{
    int *listener;
    uint32_t ret = 0U;
    int offset = 0;
    int rows = 7;

    do {
        if (((int)(uintptr_t)self->base.irq_mux.contexts[offset + 0] == event_id) &&
            (listener = (int *)self->base.irq_mux.listeners[offset + 0], listener != (int *)0)) {
            ret = (((vtbl_entry *)(*listener))[2].fn)(
                (int)((vtbl_entry *)(*listener))[2].adj + (int)listener, event_id, arg);
        }
        if (((int)(uintptr_t)self->base.irq_mux.contexts[offset + 1] == event_id) &&
            (listener = (int *)self->base.irq_mux.listeners[offset + 1], listener != (int *)0)) {
            ret = (((vtbl_entry *)(*listener))[2].fn)(
                (int)((vtbl_entry *)(*listener))[2].adj + (int)listener, event_id, arg);
        }
        if (((int)(uintptr_t)self->base.irq_mux.contexts[offset + 2] == event_id) &&
            (listener = (int *)self->base.irq_mux.listeners[offset + 2], listener != (int *)0)) {
            ret = (((vtbl_entry *)(*listener))[2].fn)(
                (int)((vtbl_entry *)(*listener))[2].adj + (int)listener, event_id, arg);
        }
        if (((int)(uintptr_t)self->base.irq_mux.contexts[offset + 3] == event_id) &&
            (listener = (int *)self->base.irq_mux.listeners[offset + 3], listener != (int *)0)) {
            ret = (((vtbl_entry *)(*listener))[2].fn)(
                (int)((vtbl_entry *)(*listener))[2].adj + (int)listener, event_id, arg);
        }
        rows--;
        offset += 4;
    } while (-1 < rows);
    return ret;
}
