#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "serial_baud_eeprom_drivers.h"
#include "object_base.h"
#include "sys_ctrl_subsys_mgr.h"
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

/* @k10d get_or_create_singleton_object_10442b98 @ 0x10442b98
 * name: verified (SysCtrlSubsysMgr singleton accessor at SDRAM 0x8001ef54)
 * unit: hardware
 * @end */
SysCtrlSubsysMgr *sys_ctrl_subsys_mgr_get_instance(void)
{
    if (iRam8001ef5c == 0) {
        iRam8001ef5c = 1;
        sys_ctrl_subsys_mgr_new((SysCtrlSubsysMgr *)(void *)0x8001ef54/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fd44/*SDRAM*/);
    }
    return (SysCtrlSubsysMgr *)(void *)0x8001ef54/*SDRAM*/;
}

/* @k10d initialize_subsystem_object_10442bca @ 0x10442bca
 * name: verified (SysCtrlSubsysMgr vslot[2]: build 0x5c000000 config and init cls_105a0d5c)
 * unit: hardware
 * @end */
uint32_t sys_ctrl_subsys_mgr_init_driver(SysCtrlSubsysMgr *self)
{
    SysCtrlIrqCfg cfg;
    void *registry;
    ServiceBase *drv;
    uint32_t ret = 0U;

    sys_ctrl_irq_cfg_new(&cfg);
    registry = (void *)service_registry_get_instance();
    cfg.parent_irq_ctrl = (uintptr_t)service_registry_lookup(registry, 0x0f);
    cfg.enable_reg = (volatile uint16_t *)0x5c000002;
    cfg.status_reg = (volatile uint16_t *)0x5c000004;
    cfg.reg_06 = (volatile uint16_t *)0x5c000006;
    cfg.reg_16 = (volatile uint16_t *)0x5c000016;
    cfg.reg_00 = (volatile uint16_t *)0x5c000000;
    cfg.reg_18 = (volatile uint16_t *)0x5c000018;
    cfg.service_id = 0xa6;
    cfg.irq_id = 0x49U;

    drv = (ServiceBase *)(void *)sys_ctrl_irq_driver_new((SysCtrlIrqDriver *)0, &cfg);
    self->driver = drv;
    if (drv != (ServiceBase *)0) {
        ret = drv_vcall_init(drv);
    }
    sys_ctrl_irq_cfg_delete(&cfg, 2U);
    return ret;
}

/* @k10d invoke_virtual_slot_two_10442c5e @ 0x10442c5e
 * name: verified (SysCtrlSubsysMgr vslot[3]: start owned system control driver)
 * unit: hardware
 * @end */
uint32_t sys_ctrl_subsys_mgr_start_driver(SysCtrlSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_start(self->driver);
    }
    return 1U;
}

/* @k10d release_owned_object_10442c84 @ 0x10442c84
 * name: verified (SysCtrlSubsysMgr vslot[4]: stop, delete, and clear owned system control driver)
 * unit: hardware
 * @end */
void sys_ctrl_subsys_mgr_stop_driver(SysCtrlSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_stop(self->driver);
        if (self->driver != (ServiceBase *)0) {
            drv_vcall_delete(self->driver, 3U);
        }
    }
    self->driver = (ServiceBase *)0;
}

/* @k10d cls_105a0db4_new @ 0x10442cce
 * name: verified (SysCtrlSubsysMgr ctor; SubsystemBase + NULL driver slot, vtable 0x105a0db4)
 * unit: hardware
 * @end */
SysCtrlSubsysMgr *sys_ctrl_subsys_mgr_new(SysCtrlSubsysMgr *self)
{
    if ((self != (SysCtrlSubsysMgr *)0) ||
        (self = (SysCtrlSubsysMgr *)heap_alloc((void *)sizeof(SysCtrlSubsysMgr)),
         self != (SysCtrlSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a0db4/*ROM*/;
        self->driver = (ServiceBase *)0;
    }
    return self;
}

/* @k10d cls_105a0db4_delete @ 0x10442d08
 * name: verified (SysCtrlSubsysMgr deleting dtor; stops driver and destroys SubsystemBase)
 * unit: hardware
 * @end */
void sys_ctrl_subsys_mgr_delete(SysCtrlSubsysMgr *self, uint32_t flags)
{
    if (self != (SysCtrlSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a0db4/*ROM*/;
        sys_ctrl_subsys_mgr_stop_driver(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
