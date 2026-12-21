#ifndef K10D_IRQ_DRIVER_BASE_H
#define K10D_IRQ_DRIVER_BASE_H

#include <stdint.h>
#include "irq_dispatcher.h"

/*
 * ServiceBase (cls_1059e2b8, 0x08 bytes) — root base class for hardware
 * drivers registered in the global ServiceRegistry (Unit 104).
 */
typedef struct ServiceBase {
    int32_t  service_id; /* +0x00: registered ServiceRegistry ID */
    uint32_t vtable;     /* +0x04: ROM vtable pointer (0x1059e2b8) */
} ServiceBase;
_Static_assert(sizeof(ServiceBase) == 0x8, "ServiceBase size");

/*
 * IrqSourceDriverBase (cls_1059e2e0, 0x10 bytes) — MI base class combining
 * ServiceBase (+0x00, vtable 0x1059e2e0) and IrqSourceSlot (+0x08, secondary
 * vtable 0x1059e308, adj -8).
 */
typedef struct IrqSourceDriverBase {
    ServiceBase   base;     /* +0x00..+0x07 */
    IrqSourceSlot irq_slot; /* +0x08..+0x0f */
} IrqSourceDriverBase;
_Static_assert(sizeof(IrqSourceDriverBase) == 0x10, "IrqSourceDriverBase size");

/*
 * IrqMuxDriverBase (cls_1059e330, 0x10c bytes) — MI base class combining
 * ServiceBase (+0x00, vtable 0x1059e330) and IrqDispatcher (+0x08, secondary
 * vtable 0x1059e358, adj -8).
 */
typedef struct IrqMuxDriverBase {
    ServiceBase   base;    /* +0x00..+0x07 */
    IrqDispatcher irq_mux; /* +0x08..+0x10b */
} IrqMuxDriverBase;
_Static_assert(sizeof(IrqMuxDriverBase) == 0x10c, "IrqMuxDriverBase size");

void service_base_new(ServiceBase *self);
void service_base_delete(ServiceBase *self, uint32_t flags);

IrqSourceDriverBase *irq_source_driver_base_new(IrqSourceDriverBase *self);
void irq_source_driver_base_delete(IrqSourceDriverBase *self, uint32_t flags);
uint32_t irq_source_driver_base_register_service(IrqSourceDriverBase *self, int32_t service_id);
uint32_t irq_source_driver_base_bind_irq(IrqSourceDriverBase *self, uint32_t irq_num);

IrqMuxDriverBase *irq_mux_driver_base_new(IrqMuxDriverBase *self);
void irq_mux_driver_base_delete(IrqMuxDriverBase *self, uint32_t flags);
uint32_t irq_mux_driver_base_register_service(IrqMuxDriverBase *self, int32_t service_id);
uint32_t irq_mux_driver_base_bind_irq(IrqMuxDriverBase *self, uint32_t irq_num);


/*
 * TimerDriverBase (cls_105a0648, 0x10 bytes) — inherits IrqSourceDriverBase
 * (primary vtable 0x105a0648, secondary vtable 0x105a06c0). Base for reload
 * and interval timer channel drivers (cls_105a04cc, cls_105a05a0).
 */
typedef struct TimerDriverBase {
    IrqSourceDriverBase base; /* +0x00..+0x0f */
} TimerDriverBase;
_Static_assert(sizeof(TimerDriverBase) == 0x10, "TimerDriverBase size");

TimerDriverBase *timer_driver_base_new(TimerDriverBase *self);
void             timer_driver_base_delete(TimerDriverBase *self, uint32_t flags);

#endif /* K10D_IRQ_DRIVER_BASE_H */
