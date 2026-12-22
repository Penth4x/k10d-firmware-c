#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "display_ctl_driver.h"
#include "display_ctl_subsys_mgr.h"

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

/* @k10d get_or_create_singleton_object_10442ecc @ 0x10442ecc
 * name: verified (DisplayCtlSubsysMgr singleton accessor at SDRAM 0x8001ef60)
 * unit: hardware
 * @end */
DisplayCtlSubsysMgr *display_ctl_subsys_mgr_get_instance(void)
{
    if (iRam8001ef68 == 0) {
        iRam8001ef68 = 1;
        display_ctl_subsys_mgr_new((DisplayCtlSubsysMgr *)(void *)0x8001ef60/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fd58/*SDRAM*/);
    }
    return (DisplayCtlSubsysMgr *)(void *)0x8001ef60/*SDRAM*/;
}

/* @k10d create_and_init_subobject @ 0x10442efe
 * name: verified (DisplayCtlSubsysMgr vslot[2]: build 0x5c001000 config and init cls_105a0df8)
 * unit: hardware
 * @end */
uint32_t display_ctl_subsys_mgr_init_driver(DisplayCtlSubsysMgr *self)
{
    DisplayCtlConfig cfg;
    DisplayCtlDriver *drv;
    uint32_t ret = 0U;

    display_ctl_config_new(&cfg);
    cfg.reg_ctrl0  = (volatile uint16_t *)0x5c001000U;
    cfg.reg_ctrl1  = (volatile uint16_t *)0x5c001004U;
    cfg.service_id = 0xa5;

    drv = display_ctl_driver_new((DisplayCtlDriver *)0, &cfg);
    self->driver = (drv != (DisplayCtlDriver *)0) ? &drv->base.base : (ServiceBase *)0;
    if (self->driver != (ServiceBase *)0) {
        ret = drv_vcall_init(self->driver);
    }
    display_ctl_config_delete(&cfg, 2U);
    return ret;
}

/* @k10d invoke_virtual_slot_two_on_member @ 0x10442f6c
 * name: verified (DisplayCtlSubsysMgr vslot[3]: start owned display-control driver)
 * unit: hardware
 * @end */
uint32_t display_ctl_subsys_mgr_start_driver(DisplayCtlSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_start(self->driver);
    }
    return 1U;
}

/* @k10d release_owned_object_10442f92 @ 0x10442f92
 * name: verified (DisplayCtlSubsysMgr vslot[4]: stop, delete, and clear owned display-control driver)
 * unit: hardware
 * @end */
void display_ctl_subsys_mgr_stop_driver(DisplayCtlSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_stop(self->driver);
        if (self->driver != (ServiceBase *)0) {
            drv_vcall_delete(self->driver, 3U);
        }
    }
    self->driver = (ServiceBase *)0;
}

/* @k10d cls_105a0e48_new @ 0x10442fdc
 * name: verified (DisplayCtlSubsysMgr ctor; SubsystemBase + NULL driver slot, vtable 0x105a0e48)
 * unit: hardware
 * @end */
DisplayCtlSubsysMgr *display_ctl_subsys_mgr_new(DisplayCtlSubsysMgr *self)
{
    if ((self != (DisplayCtlSubsysMgr *)0) ||
        (self = (DisplayCtlSubsysMgr *)heap_alloc((void *)sizeof(DisplayCtlSubsysMgr)),
         self != (DisplayCtlSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a0e48/*ROM*/;
        self->driver = (ServiceBase *)0;
    }
    return self;
}

/* @k10d cls_105a0e48_delete @ 0x10443016
 * name: verified (DisplayCtlSubsysMgr deleting dtor; stops driver and destroys SubsystemBase)
 * unit: hardware
 * @end */
void display_ctl_subsys_mgr_delete(DisplayCtlSubsysMgr *self, uint32_t flags)
{
    if (self != (DisplayCtlSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a0e48/*ROM*/;
        display_ctl_subsys_mgr_stop_driver(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
