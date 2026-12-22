/* ---------------------------------------------------------------------------
 * imaging_irq_mux_drivers.h — PRIME Imaging IRQ-Mux Drivers (19 functions)
 *
 * Three IrqMuxDriverBase (0x10c B) subclasses registered by IrqMuxSubsysMgr:
 * - ImagingIrqMux48Driver (cls_105a07cc, svc 0x0e, IRQ 0x20, sub-IRQs 0x3e..0x3f)
 * - ImagingIrqMux49Driver (cls_105a0774, svc 0x0f, IRQ 0x23, sub-IRQs 0x45..0x49)
 * - ImagingIrqMux50Driver (cls_105a0978, svc 0x10, IRQ 0x22, sub-IRQs 0x41..0x43)
 * --------------------------------------------------------------------------- */
#ifndef K10D_IMAGING_IRQ_MUX_DRIVERS_H
#define K10D_IMAGING_IRQ_MUX_DRIVERS_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct ImagingIrqMux49Driver {
    IrqMuxDriverBase base; /* +0x00..+0x10b: vtables 0x105a0774 / 0x105a07a4 */
} ImagingIrqMux49Driver;
_Static_assert(sizeof(ImagingIrqMux49Driver) == 0x10c, "ImagingIrqMux49Driver size");
_Static_assert(offsetof(ImagingIrqMux49Driver, base) == 0x00, "ImagingIrqMux49Driver.base");

typedef struct ImagingIrqMux48Driver {
    IrqMuxDriverBase base; /* +0x00..+0x10b: vtables 0x105a07cc / 0x105a07fc */
} ImagingIrqMux48Driver;
_Static_assert(sizeof(ImagingIrqMux48Driver) == 0x10c, "ImagingIrqMux48Driver size");
_Static_assert(offsetof(ImagingIrqMux48Driver, base) == 0x00, "ImagingIrqMux48Driver.base");

typedef struct ImagingIrqMux50Driver {
    IrqMuxDriverBase base; /* +0x00..+0x10b: vtables 0x105a0978 / 0x105a09a8 */
} ImagingIrqMux50Driver;
_Static_assert(sizeof(ImagingIrqMux50Driver) == 0x10c, "ImagingIrqMux50Driver size");
_Static_assert(offsetof(ImagingIrqMux50Driver, base) == 0x00, "ImagingIrqMux50Driver.base");

/* ImagingIrqMux49Driver (cls_105a0774, IRQ 0x23) */
ImagingIrqMux49Driver *imaging_irq_mux49_new(ImagingIrqMux49Driver *self);
void     imaging_irq_mux49_delete(ImagingIrqMux49Driver *self, uint32_t flags);
uint32_t imaging_irq_mux49_vslot2_ok(void);
uint32_t imaging_irq_mux49_vslot3_ok(void);
uint32_t imaging_irq_mux49_vslot4_noop(uint32_t self_raw);
uint32_t imaging_irq_mux49_isr(ImagingIrqMux49Driver *self, int irq_num);
uint32_t imaging_irq_mux49_dispatch(ImagingIrqMux49Driver *self, int event_id, uint32_t arg);

/* ImagingIrqMux48Driver (cls_105a07cc, IRQ 0x20 / vec 48) */
ImagingIrqMux48Driver *imaging_irq_mux48_new(ImagingIrqMux48Driver *self);
void     imaging_irq_mux48_delete(ImagingIrqMux48Driver *self, uint32_t flags);
uint32_t imaging_irq_mux48_vslot2_ok(void);
uint32_t imaging_irq_mux48_vslot3_ok(void);
uint32_t imaging_irq_mux48_vslot4_noop(uint32_t self_raw);
uint32_t imaging_irq_mux48_isr(ImagingIrqMux48Driver *self, int irq_num, uint32_t arg);
void     imaging_irq_mux48_unmask_sd_irq(uint32_t self_raw);
uint32_t imaging_irq_mux48_dispatch(ImagingIrqMux48Driver *self, int event_id, uint32_t arg);

/* ImagingIrqMux50Driver (cls_105a0978, IRQ 0x22 / vec 50) */
ImagingIrqMux50Driver *imaging_irq_mux50_new(ImagingIrqMux50Driver *self);
void     imaging_irq_mux50_delete(ImagingIrqMux50Driver *self, uint32_t flags);
uint32_t imaging_irq_mux50_vslot2_ok(void);
uint32_t imaging_irq_mux50_vslot3_ok(void);
uint32_t imaging_irq_mux50_vslot4_noop(uint32_t self_raw);
uint32_t imaging_irq_mux50_isr(ImagingIrqMux50Driver *self, int irq_num);
uint32_t imaging_irq_mux50_dispatch(ImagingIrqMux50Driver *self, int event_id, uint32_t arg);

#endif /* K10D_IMAGING_IRQ_MUX_DRIVERS_H */
