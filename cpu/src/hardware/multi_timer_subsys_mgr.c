#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "multi_timer_ch_driver.h"
#include "rtos_mutex.h"
#include "object_base.h"
#include "multi_timer_subsys_mgr.h"
#include "service_registry.h"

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

/* @k10d get_or_create_singleton_object_1043effc @ 0x1043effc
 * name: verified (MultiTimerSubsysMgr singleton accessor at SDRAM 0x8001eeb0)
 * unit: hardware
 * @end */
MultiTimerSubsysMgr *multi_timer_subsys_mgr_get_instance(void)
{
    if (iRam8001ef00 == 0) {
        iRam8001ef00 = 1;
        multi_timer_subsys_mgr_new((MultiTimerSubsysMgr *)(void *)0x8001eeb0/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fccc/*SDRAM*/);
    }
    return (MultiTimerSubsysMgr *)(void *)0x8001eeb0/*SDRAM*/;
}

/* @k10d create_and_configure_twelve_objects @ 0x1043f034
 * name: verified (MultiTimerSubsysMgr vslot[2]: init 3x4 cls_105a09fc channels at 0x5c003000..3150)
 * unit: hardware
 * @end */
uint32_t multi_timer_subsys_mgr_init_channels(MultiTimerSubsysMgr *self)
{
    uint32_t cfg[20];
    void *registry;
    ServiceBase *drv;
    uint32_t ret = 0U;
    uint32_t g;
    uint32_t c;

    for (g = 0U; g < 3U; g++) {
        rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)(&self->locks[g]), 1, 0x1f);
    }
    registry = (void *)service_registry_get_instance();
    multi_timer_ch_config_new((MultiTimerChConfig *)(void *)cfg);
    cfg[19] = service_registry_lookup(registry, 0x0dU);

    for (g = 0U; g < 3U; g++) {
        uint32_t base = 0x5c003000U + (g * 0x80U);
        cfg[2]  = base + 0x00U;
        cfg[3]  = base + 0x02U;
        cfg[8]  = base + 0x27U;
        cfg[13] = base + 0x50U;
        cfg[15] = g;
        cfg[18] = (uint32_t)(uintptr_t)&self->locks[g];

        for (c = 0U; c < 4U; c++) {
            uint32_t idx = (g * 4U) + c;
            if (g == 0U) {
                cfg[0] = service_registry_lookup(registry, 0x32U + c);
                cfg[1] = service_registry_lookup(registry, 0x28U + c);
            } else if (g == 1U) {
                if (c == 0U) {
                    cfg[0] = service_registry_lookup(registry, 0x76U);
                }
                cfg[1] = service_registry_lookup(registry, 0x6fU + c);
            } else {
                cfg[0] = service_registry_lookup(registry, 0x32U + c);
                cfg[1] = service_registry_lookup(registry, 0x73U + c);
            }
            cfg[4]  = base + 0x04U + (c * 8U);
            cfg[5]  = base + 0x06U + (c * 8U);
            cfg[6]  = base + 0x08U + (c * 8U);
            cfg[7]  = base + 0x0aU + (c * 8U);
            cfg[9]  = base + 0x28U + (c * 4U);
            cfg[10] = base + 0x2aU + (c * 4U);
            cfg[11] = base + 0x40U + (c * 4U);
            cfg[12] = base + 0x42U + (c * 4U);
            cfg[14] = c;
            cfg[16] = 0x90U + idx;
            cfg[17] = 0x31U + idx;

            drv = (ServiceBase *)(void *)multi_timer_ch_driver_new((MultiTimerChDriver *)0, (const MultiTimerChConfig *)(const void *)cfg);
            self->channels[idx] = drv;
            if (drv != (ServiceBase *)0) {
                ret = drv_vcall_init(drv);
            }
        }
    }

    multi_timer_ch_config_delete((MultiTimerChConfig *)(void *)cfg, 2U);
    return ret;
}

/* @k10d invoke_virtual_slot_on_four_members @ 0x1043f8f8
 * name: verified (MultiTimerSubsysMgr vslot[3]: start all 13 channel slots)
 * unit: hardware
 * @end */
uint32_t multi_timer_subsys_mgr_start_channels(MultiTimerSubsysMgr *self)
{
    uint32_t i;

    for (i = 0U; i < 13U; i++) {
        if (self->channels[i] != (ServiceBase *)0) {
            drv_vcall_start(self->channels[i]);
        }
    }
    return 1U;
}

/* @k10d destroy_member_objects_1043f9b0 @ 0x1043f9b0
 * name: verified (MultiTimerSubsysMgr vslot[4]: stop and destroy all 13 channel slots)
 * unit: hardware
 * @end */
void multi_timer_subsys_mgr_stop_channels(MultiTimerSubsysMgr *self)
{
    uint32_t i;

    for (i = 0U; i < 13U; i++) {
        if (self->channels[i] != (ServiceBase *)0) {
            drv_vcall_stop(self->channels[i]);
            if (self->channels[i] != (ServiceBase *)0) {
                drv_vcall_delete(self->channels[i], 3U);
            }
        }
        self->channels[i] = (ServiceBase *)0;
    }
}

/* @k10d cls_105a0a54_new @ 0x1043fa18
 * name: verified (MultiTimerSubsysMgr ctor; SubsystemBase + 3 mutexes, vtable 0x105a0a54)
 * unit: hardware
 * @end */
MultiTimerSubsysMgr *multi_timer_subsys_mgr_new(MultiTimerSubsysMgr *self)
{
    if ((self != (MultiTimerSubsysMgr *)0) ||
        (self = (MultiTimerSubsysMgr *)heap_alloc((void *)sizeof(MultiTimerSubsysMgr)),
         self != (MultiTimerSubsysMgr *)0)) {
        uint32_t i;
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a0a54/*ROM*/;
        for (i = 0U; i < 3U; i++) {
            rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)(&self->locks[i]));
        }
        for (i = 0U; i < 13U; i++) {
            self->channels[i] = (ServiceBase *)0;
        }
    }
    return self;
}

/* @k10d cls_105a0a54_delete @ 0x1043fa98
 * name: verified (MultiTimerSubsysMgr deleting dtor)
 * unit: hardware
 * @end */
void multi_timer_subsys_mgr_delete(MultiTimerSubsysMgr *self, uint32_t flags)
{
    if (self != (MultiTimerSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a0a54/*ROM*/;
        multi_timer_subsys_mgr_stop_channels(self);
        rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)(&self->locks[2]), 2U);
        rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)(&self->locks[1]), 2U);
        rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)(&self->locks[0]), 2U);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
