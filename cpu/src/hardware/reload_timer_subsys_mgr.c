#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "reload_timer_subsys_mgr.h"
#include "reload_timer_channel.h"
#include "base_timer_channel.h"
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

/* @k10d get_or_create_singleton_object_1043c90e @ 0x1043c90e
 * name: verified (ReloadTimerSubsysMgr singleton accessor at SDRAM 0x8001ee34)
 * unit: hardware
 * @end */
ReloadTimerSubsysMgr *reload_timer_subsys_mgr_get_instance(void)
{
    if (iRam8001ee50 == 0) {
        iRam8001ee50 = 1;
        reload_timer_subsys_mgr_new((ReloadTimerSubsysMgr *)(void *)0x8001ee34/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fca4/*SDRAM*/);
    }
    return (ReloadTimerSubsysMgr *)(void *)0x8001ee34/*SDRAM*/;
}

/* @k10d init_channel_objects @ 0x1043c940
 * name: verified (ReloadTimerSubsysMgr vslot[2]: init 2 base timers + 4 reload timers at 0x5c002000..3c)
 * unit: hardware
 * @end */
uint32_t reload_timer_subsys_mgr_init_channels(ReloadTimerSubsysMgr *self)
{
    BaseTimerChannelConfig base_cfg;
    ReloadTimerChannelConfig reload_cfg;
    void *registry = (void *)service_registry_get_instance();
    ServiceBase *drv;
    uint32_t ret = 0U;
    uint32_t i;

    base_timer_channel_config_new(&base_cfg);
    for (i = 0U; i < 2U; i++) {
        uint32_t reg_base = 0x50U + (i * 8U);
        base_cfg.pin_a = service_registry_lookup(registry, 0x42U + i);
        base_cfg.pin_b = service_registry_lookup(registry, 0x45U + i);
        base_cfg.tmcsr_addr = reg_base + 6U;
        base_cfg.tmrlr_addr = reg_base + 0U;
        base_cfg.aux_addr = reg_base + 4U;
        base_cfg.tmr_addr = reg_base + 2U;
        base_cfg.service_id = (int32_t)(0x8aU + i);
        base_cfg.irq_num = 9U + i;
        {
            BaseTimerChannel *ch = base_timer_channel_new((BaseTimerChannel *)0, &base_cfg);
            drv = (ch != (BaseTimerChannel *)0) ? &ch->base.base.base : (ServiceBase *)0;
        }
        self->channels[i] = drv;
        if (drv != (ServiceBase *)0) {
            ret = drv_vcall_init(drv);
        }
    }

    reload_timer_channel_config_new(&reload_cfg);
    reload_cfg.irq_mux = (IrqMuxDriverBase *)(uintptr_t)service_registry_lookup(registry, 0x0cU);
    for (i = 0U; i < 4U; i++) {
        uint32_t mmio_base = 0x5c002000U + (i * 0x10U);
        if (i < 3U) {
            reload_cfg.pin_a = (void *)(uintptr_t)service_registry_lookup(registry, 0x28U + i);
        } else {
            reload_cfg.pin_a = (void *)0;
            (void)service_registry_lookup(registry, 0x30U);
        }
        reload_cfg.pin_b = (void *)0;
        reload_cfg.tmcsr_reg = (volatile uint16_t *)(uintptr_t)(mmio_base + 0x0U);
        reload_cfg.tmrlr_reg = (volatile uint32_t *)(uintptr_t)(mmio_base + 0x8U);
        reload_cfg.aux_reg = (volatile uint32_t *)(uintptr_t)(mmio_base + 0xcU);
        reload_cfg.tmr_reg = (volatile uint32_t *)(uintptr_t)(mmio_base + 0x4U);
        reload_cfg.service_id = (int32_t)(0x8cU + i);
        reload_cfg.irq_num = 0x2cU + i;
        {
            ReloadTimerChannel *ch = reload_timer_channel_new((ReloadTimerChannel *)0, &reload_cfg);
            drv = (ch != (ReloadTimerChannel *)0) ? &ch->base.base.base : (ServiceBase *)0;
        }
        self->channels[2U + i] = drv;
        if (drv != (ServiceBase *)0) {
            ret = drv_vcall_init(drv);
        }
    }

    reload_timer_channel_config_delete(&reload_cfg, 2U);
    base_timer_channel_config_delete(&base_cfg, 2U);
    return ret;
}

/* @k10d invoke_virtual_slot_two_on_three_slots @ 0x1043cc38
 * name: verified (ReloadTimerSubsysMgr vslot[3]: start all 6 owned timer drivers)
 * unit: hardware
 * @end */
uint32_t reload_timer_subsys_mgr_start_channels(ReloadTimerSubsysMgr *self)
{
    uint32_t i;

    for (i = 0U; i < 6U; i++) {
        if (self->channels[i] != (ServiceBase *)0) {
            drv_vcall_start(self->channels[i]);
        }
    }
    return 1U;
}

/* @k10d destroy_member_objects_1043ccca @ 0x1043ccca
 * name: verified (ReloadTimerSubsysMgr vslot[4]: stop and destroy channels[1..5]; preserves stock slot-0 skip)
 * unit: hardware
 * @end */
void reload_timer_subsys_mgr_stop_channels(ReloadTimerSubsysMgr *self)
{
    uint32_t i;

    /* Stock ROM iterates 5 slots starting at offset +0x08 (channels[1..5]), skipping channels[0]. */
    for (i = 1U; i < 6U; i++) {
        if (self->channels[i] != (ServiceBase *)0) {
            drv_vcall_stop(self->channels[i]);
            if (self->channels[i] != (ServiceBase *)0) {
                drv_vcall_delete(self->channels[i], 3U);
            }
        }
        self->channels[i] = (ServiceBase *)0;
    }
}

/* @k10d cls_105a06e8_new @ 0x1043cd32
 * name: verified (ReloadTimerSubsysMgr ctor; SubsystemBase, vtable 0x105a06e8)
 * unit: hardware
 * @end */
ReloadTimerSubsysMgr *reload_timer_subsys_mgr_new(ReloadTimerSubsysMgr *self)
{
    if ((self != (ReloadTimerSubsysMgr *)0) ||
        (self = (ReloadTimerSubsysMgr *)heap_alloc((void *)sizeof(ReloadTimerSubsysMgr)),
         self != (ReloadTimerSubsysMgr *)0)) {
        uint32_t i;
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a06e8/*ROM*/;
        for (i = 0U; i < 6U; i++) {
            self->channels[i] = (ServiceBase *)0;
        }
    }
    return self;
}

/* @k10d cls_105a06e8_delete @ 0x1043cd88
 * name: verified (ReloadTimerSubsysMgr deleting dtor)
 * unit: hardware
 * @end */
void reload_timer_subsys_mgr_delete(ReloadTimerSubsysMgr *self, uint32_t flags)
{
    if (self != (ReloadTimerSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a06e8/*ROM*/;
        reload_timer_subsys_mgr_stop_channels(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
