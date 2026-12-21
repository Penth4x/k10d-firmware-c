#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "service_registry.h"

/* @k10d cls_1059e2b8_new @ 0x10427572
 * name: verified (ServiceBase ctor; heap_alloc(0x8), stores vtable 0x1059e2b8, zeroes service_id)
 * unit: hardware
 * @end */
void service_base_new(ServiceBase *self)
{
    if ((self != (ServiceBase *)0) ||
        (self = (ServiceBase *)heap_alloc((void *)sizeof(ServiceBase)), self != (ServiceBase *)0)) {
        self->vtable = (uint32_t)(void *)0x1059e2b8/*ROM*/;
        self->service_id = 0;
    }
}

/* @k10d cls_1059e2b8_delete @ 0x10427598
 * name: verified (ServiceBase deleting dtor; restores vtable 0x1059e2b8, frees when flags&1)
 * unit: hardware
 * @end */
void service_base_delete(ServiceBase *self, uint32_t flags)
{
    if (self != (ServiceBase *)0) {
        self->vtable = (uint32_t)(void *)0x1059e2b8/*ROM*/;
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d cls_1059e2e0_new @ 0x104275ba
 * name: verified (IrqSourceDriverBase ctor; ServiceBase + IrqSourceSlot MI, vtables 0x1059e2e0 / 0x1059e308)
 * unit: hardware
 * @end */
IrqSourceDriverBase *irq_source_driver_base_new(IrqSourceDriverBase *self)
{
    if ((self != (IrqSourceDriverBase *)0) ||
        (self = (IrqSourceDriverBase *)heap_alloc((void *)sizeof(IrqSourceDriverBase)),
         self != (IrqSourceDriverBase *)0)) {
        service_base_new(&self->base);
        irq_source_slot_new(&self->irq_slot);
        self->base.vtable = (uint32_t)(void *)0x1059e2e0/*ROM*/;
        self->irq_slot.vtable = (uint32_t)(void *)0x1059e308/*ROM*/;
    }
    return self;
}

/* @k10d cls_1059e2e0_delete @ 0x10427606
 * name: verified (IrqSourceDriverBase deleting dtor; destroys IrqSourceSlot then ServiceBase)
 * unit: hardware
 * @end */
void irq_source_driver_base_delete(IrqSourceDriverBase *self, uint32_t flags)
{
    if (self != (IrqSourceDriverBase *)0) {
        self->base.vtable = (uint32_t)(void *)0x1059e2e0/*ROM*/;
        self->irq_slot.vtable = (uint32_t)(void *)0x1059e308/*ROM*/;
        irq_source_slot_delete(&self->irq_slot, 0U);
        service_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d store_value_if_valid @ 0x10427656
 * name: verified (register IrqSourceDriverBase in global ServiceRegistry and record service_id)
 * unit: hardware
 * @end */
uint32_t irq_source_driver_base_register_service(IrqSourceDriverBase *self, int32_t service_id)
{
    void *registry = (void *)service_registry_get_instance();
    if ((registry != (void *)0) && (service_registry_register(registry, service_id, self) != 0)) {
        self->base.service_id = service_id;
        return 1U;
    }
    return 0U;
}

/* @k10d init_object_field_via_helper @ 0x10427688
 * name: verified (bind IrqSourceDriverBase's embedded IrqSourceSlot to global IRQ table)
 * unit: hardware
 * @end */
uint32_t irq_source_driver_base_bind_irq(IrqSourceDriverBase *self, uint32_t irq_num)
{
    int irq_table = irq_dispatch_prologue();
    if ((irq_table != 0) && (irq_table_register_slot(irq_table, irq_num, &self->irq_slot) != 0)) {
        return 1U;
    }
    return 0U;
}

/* @k10d cls_1059e330_new @ 0x104276ba
 * name: verified (IrqMuxDriverBase ctor; ServiceBase + IrqDispatcher MI, vtables 0x1059e330 / 0x1059e358)
 * unit: hardware
 * @end */
IrqMuxDriverBase *irq_mux_driver_base_new(IrqMuxDriverBase *self)
{
    if ((self != (IrqMuxDriverBase *)0) ||
        (self = (IrqMuxDriverBase *)heap_alloc((void *)sizeof(IrqMuxDriverBase)),
         self != (IrqMuxDriverBase *)0)) {
        service_base_new(&self->base);
        irq_dispatcher_new(&self->irq_mux);
        self->base.vtable = (uint32_t)(void *)0x1059e330/*ROM*/;
        self->irq_mux.vtable = (uint32_t)(void *)0x1059e358/*ROM*/;
    }
    return self;
}

/* @k10d cls_1059e330_delete @ 0x10427708
 * name: verified (IrqMuxDriverBase deleting dtor; destroys IrqDispatcher then ServiceBase)
 * unit: hardware
 * @end */
void irq_mux_driver_base_delete(IrqMuxDriverBase *self, uint32_t flags)
{
    if (self != (IrqMuxDriverBase *)0) {
        self->base.vtable = (uint32_t)(void *)0x1059e330/*ROM*/;
        self->irq_mux.vtable = (uint32_t)(void *)0x1059e358/*ROM*/;
        irq_dispatcher_delete(&self->irq_mux, 0U);
        service_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d set_value_if_valid @ 0x10427758
 * name: verified (register IrqMuxDriverBase in global ServiceRegistry and record service_id)
 * unit: hardware
 * @end */
uint32_t irq_mux_driver_base_register_service(IrqMuxDriverBase *self, int32_t service_id)
{
    void *registry = (void *)service_registry_get_instance();
    if ((registry != (void *)0) && (service_registry_register(registry, service_id, self) != 0)) {
        self->base.service_id = service_id;
        return 1U;
    }
    return 0U;
}

/* @k10d call_helper_with_offset_arg_1042778a @ 0x1042778a
 * name: verified (bind IrqMuxDriverBase's embedded IrqDispatcher to global IRQ table)
 * unit: hardware
 * @end */
uint32_t irq_mux_driver_base_bind_irq(IrqMuxDriverBase *self, uint32_t irq_num)
{
    int irq_table = irq_dispatch_prologue();
    if ((irq_table != 0) && (irq_table_register_slot(irq_table, irq_num, &self->irq_mux) != 0)) {
        return 1U;
    }
    return 0U;
}

/* @k10d cls_105a0648_new @ 0x1043c88c
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a0648; returns param_1)
 * unit: hardware
 * @end */
TimerDriverBase *timer_driver_base_new(TimerDriverBase *self)
{
    if ((self != (TimerDriverBase *)0) ||
        (self = (TimerDriverBase *)heap_alloc((void *)sizeof(TimerDriverBase)),
         self != (TimerDriverBase *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable = 0x105a0648U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a06c0U/*ROM*/;
    }
    return self;
}

/* @k10d cls_105a0648_delete @ 0x1043c8cc
 * name: verified (structural evidence: stores vtable 0x105a0648 to *this; heap_free(this) under (param_2 & 1))
 * unit: hardware
 * @end */
void timer_driver_base_delete(TimerDriverBase *self, uint32_t flags)
{
    if (self != (TimerDriverBase *)0) {
        self->base.base.vtable = 0x105a0648U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a06c0U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
