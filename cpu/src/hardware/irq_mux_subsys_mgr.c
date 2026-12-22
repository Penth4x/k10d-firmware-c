#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "object_base.h"
#include "irq_mux_subsys_mgr.h"
#include "imaging_irq_mux_drivers.h"
#include "multi_timer_irq_mux.h"
#include "service_registry.h"
#include "reload_timer_irq_mux.h"
#include "ext_irq_pin_driver.h"

static inline uint32_t drv_vcall_init(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    return (uint32_t)vt[2].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[2].adj, 0U);
}

static inline void drv_vcall_start(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[3].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[3].adj, 0U);
}

static inline void drv_vcall_stop(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[4].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[4].adj);
}

static inline void drv_vcall_delete(ServiceBase *drv, uint32_t flags)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[1].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[1].adj, flags);
}

/* @k10d get_or_create_singleton_object_1043d906 @ 0x1043d906
 * name: verified (IrqMuxSubsysMgr singleton accessor at SDRAM 0x8001ee54)
 * unit: hardware
 * @end */
IrqMuxSubsysMgr *irq_mux_subsys_mgr_get_instance(void)
{
    if (iRam8001eeac == 0) {
        iRam8001eeac = 1;
        irq_mux_subsys_mgr_new((IrqMuxSubsysMgr *)(void *)0x8001ee54/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fcb8/*SDRAM*/);
    }
    return (IrqMuxSubsysMgr *)(void *)0x8001ee54/*SDRAM*/;
}

/* @k10d initialize_subsystem_object_array @ 0x1043d93e
 * name: verified (IrqMuxSubsysMgr vslot[2]: init 12 ext-IRQ drivers + 5 peripheral IRQ-mux dispatchers)
 * unit: hardware
 * @end */
uint32_t irq_mux_subsys_mgr_init_drivers(IrqMuxSubsysMgr *self)
{
    ExtIrqPinConfig cfg;
    void *registry = (void *)service_registry_get_instance();
    ServiceBase *drv;
    IrqMuxDriverBase *mux;
    uint32_t ret = 0U;
    uint32_t i;

    rtos_mutex_create_auto((RtosMutex *)(void *)&self->lock_a, 1, 0x1f);
    rtos_mutex_create_auto((RtosMutex *)(void *)&self->lock_b, 1, 0x1f);
    ext_irq_pin_config_new(&cfg);

    for (i = 0U; i < 8U; i++) {
        cfg.pin = (GpioPinDriver *)(void *)(uintptr_t)service_registry_lookup(registry, 0x47U + i);
        cfg.elvr_reg = (volatile uint16_t *)(uintptr_t)0x42U;
        cfg.enir_reg = (volatile uint8_t *)(uintptr_t)0x41U;
        cfg.eirr_reg = (volatile uint8_t *)(uintptr_t)0x40U;
        cfg.bit_index = i;
        cfg.service_id = i;
        cfg.irq_num = i;
        cfg.lock = (RtosMutex *)(void *)&self->lock_a;
        drv = &ext_irq_pin_driver_new((ExtIrqPinDriver *)0, &cfg)->base.base;
        self->ext_irq_drivers[i] = drv;
        if (drv != (ServiceBase *)0) {
            drv_vcall_init(drv);
        }
    }

    for (i = 0U; i < 4U; i++) {
        cfg.pin = (i < 2U) ? (GpioPinDriver *)(void *)(uintptr_t)service_registry_lookup(registry, 0x3fU + i) : (GpioPinDriver *)0;
        cfg.elvr_reg = (volatile uint16_t *)(uintptr_t)0x3aU;
        cfg.enir_reg = (volatile uint8_t *)(uintptr_t)0x39U;
        cfg.eirr_reg = (volatile uint8_t *)(uintptr_t)0x38U;
        cfg.bit_index = i;
        cfg.service_id = 8U + i;
        cfg.irq_num = 0x0eU + i;
        cfg.lock = (RtosMutex *)(void *)&self->lock_b;
        drv = &ext_irq_pin_driver_new((ExtIrqPinDriver *)0, &cfg)->base.base;
        self->ext_irq_drivers[8U + i] = drv;
        if (drv != (ServiceBase *)0) {
            drv_vcall_init(drv);
        }
    }

    {
        ReloadTimerIrqMux *m0 = (ReloadTimerIrqMux *)heap_alloc((void *)sizeof(ReloadTimerIrqMux));
        if (m0 != (ReloadTimerIrqMux *)0) {
            reload_timer_irq_mux_new(m0);
        }
        mux = (m0 != (ReloadTimerIrqMux *)0) ? &m0->base : (IrqMuxDriverBase *)0;
        self->mux_dispatchers[0] = mux;
        irq_mux_driver_base_register_service(mux, 0x0c);
        irq_mux_driver_base_bind_irq(self->mux_dispatchers[0], 0x25);
        drv_vcall_init(&self->mux_dispatchers[0]->base);
    }
    {
        MultiTimerIrqMux *m1 = (MultiTimerIrqMux *)heap_alloc((void *)sizeof(MultiTimerIrqMux));
        if (m1 != (MultiTimerIrqMux *)0) {
            multi_timer_irq_mux_new(m1);
        }
        mux = (m1 != (MultiTimerIrqMux *)0) ? &m1->base : (IrqMuxDriverBase *)0;
        self->mux_dispatchers[1] = mux;
        irq_mux_driver_base_register_service(mux, 0x0d);
        irq_mux_driver_base_bind_irq(self->mux_dispatchers[1], 0x24);
        drv_vcall_init(&self->mux_dispatchers[1]->base);
    }
    {
        ImagingIrqMux48Driver *m2 = (ImagingIrqMux48Driver *)heap_alloc((void *)sizeof(ImagingIrqMux48Driver));
        if (m2 != (ImagingIrqMux48Driver *)0) {
            imaging_irq_mux48_new(m2);
        }
        mux = (m2 != (ImagingIrqMux48Driver *)0) ? &m2->base : (IrqMuxDriverBase *)0;
        self->mux_dispatchers[2] = mux;
        irq_mux_driver_base_register_service(mux, 0x0e);
        irq_mux_driver_base_bind_irq(self->mux_dispatchers[2], 0x20);
        drv_vcall_init(&self->mux_dispatchers[2]->base);
    }
    {
        ImagingIrqMux49Driver *m3 = (ImagingIrqMux49Driver *)heap_alloc((void *)sizeof(ImagingIrqMux49Driver));
        if (m3 != (ImagingIrqMux49Driver *)0) {
            imaging_irq_mux49_new(m3);
        }
        mux = (m3 != (ImagingIrqMux49Driver *)0) ? &m3->base : (IrqMuxDriverBase *)0;
        self->mux_dispatchers[3] = mux;
        irq_mux_driver_base_register_service(mux, 0x0f);
        irq_mux_driver_base_bind_irq(self->mux_dispatchers[3], 0x23);
        drv_vcall_init(&self->mux_dispatchers[3]->base);
    }
    {
        ImagingIrqMux50Driver *m4 = (ImagingIrqMux50Driver *)heap_alloc((void *)sizeof(ImagingIrqMux50Driver));
        if (m4 != (ImagingIrqMux50Driver *)0) {
            imaging_irq_mux50_new(m4);
        }
        mux = (m4 != (ImagingIrqMux50Driver *)0) ? &m4->base : (IrqMuxDriverBase *)0;
        self->mux_dispatchers[4] = mux;
        irq_mux_driver_base_register_service(mux, 0x10);
        irq_mux_driver_base_bind_irq(self->mux_dispatchers[4], 0x22);
        ret = drv_vcall_init(&self->mux_dispatchers[4]->base);
    }

    ext_irq_pin_config_delete(&cfg, 2U);
    return ret;
}

/* @k10d invoke_virtual_slot_two_on_members_1043df22 @ 0x1043df22
 * name: verified (IrqMuxSubsysMgr vslot[3]: start all 12 ext-IRQ drivers + 5 IRQ-mux dispatchers)
 * unit: hardware
 * @end */
uint32_t irq_mux_subsys_mgr_start_drivers(IrqMuxSubsysMgr *self)
{
    uint32_t i;

    for (i = 0U; i < 12U; i++) {
        if (self->ext_irq_drivers[i] != (ServiceBase *)0) {
            drv_vcall_start(self->ext_irq_drivers[i]);
        }
    }
    for (i = 0U; i < 5U; i++) {
        if (self->mux_dispatchers[i] != (IrqMuxDriverBase *)0) {
            drv_vcall_start(&self->mux_dispatchers[i]->base);
        }
    }
    return 1U;
}

/* @k10d destroy_member_objects_1043e07e @ 0x1043e07e
 * name: verified (IrqMuxSubsysMgr vslot[4]: stop and destroy all 17 owned IRQ drivers)
 * unit: hardware
 * @end */
void irq_mux_subsys_mgr_stop_drivers(IrqMuxSubsysMgr *self)
{
    uint32_t i;

    for (i = 0U; i < 12U; i++) {
        if (self->ext_irq_drivers[i] != (ServiceBase *)0) {
            drv_vcall_stop(self->ext_irq_drivers[i]);
            if (self->ext_irq_drivers[i] != (ServiceBase *)0) {
                drv_vcall_delete(self->ext_irq_drivers[i], 3U);
            }
        }
        self->ext_irq_drivers[i] = (ServiceBase *)0;
    }
    for (i = 0U; i < 5U; i++) {
        if (self->mux_dispatchers[i] != (IrqMuxDriverBase *)0) {
            drv_vcall_stop(&self->mux_dispatchers[i]->base);
            if (self->mux_dispatchers[i] != (IrqMuxDriverBase *)0) {
                drv_vcall_delete(&self->mux_dispatchers[i]->base, 3U);
            }
        }
        self->mux_dispatchers[i] = (IrqMuxDriverBase *)0;
    }
}

/* @k10d cls_105a08e0_new @ 0x1043e30a
 * name: verified (IrqMuxSubsysMgr ctor; SubsystemBase + 2 mutexes, vtable 0x105a08e0)
 * unit: hardware
 * @end */
IrqMuxSubsysMgr *irq_mux_subsys_mgr_new(IrqMuxSubsysMgr *self)
{
    if ((self != (IrqMuxSubsysMgr *)0) ||
        (self = (IrqMuxSubsysMgr *)heap_alloc((void *)sizeof(IrqMuxSubsysMgr)),
         self != (IrqMuxSubsysMgr *)0)) {
        uint32_t i;
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a08e0/*ROM*/;
        rtos_mutex_new((RtosMutex *)(void *)&self->lock_a);
        rtos_mutex_new((RtosMutex *)(void *)&self->lock_b);
        for (i = 0U; i < 5U; i++) {
            self->mux_dispatchers[i] = (IrqMuxDriverBase *)0;
        }
        for (i = 0U; i < 12U; i++) {
            self->ext_irq_drivers[i] = (ServiceBase *)0;
        }
    }
    return self;
}

/* @k10d cls_105a08e0_delete @ 0x1043e394
 * name: verified (IrqMuxSubsysMgr deleting dtor)
 * unit: hardware
 * @end */
void irq_mux_subsys_mgr_delete(IrqMuxSubsysMgr *self, uint32_t flags)
{
    if (self != (IrqMuxSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a08e0/*ROM*/;
        irq_mux_subsys_mgr_stop_drivers(self);
        rtos_mutex_delete((RtosMutex *)(void *)&self->lock_b, 2U);
        rtos_mutex_delete((RtosMutex *)(void *)&self->lock_a, 2U);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
