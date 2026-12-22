#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "serial_baud_eeprom_drivers.h"
#include "object_base.h"
#include "io_port_b_subsys_mgr.h"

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

/* @k10d get_or_create_singleton_object_104418f8 @ 0x104418f8
 * name: verified (IoPortBSubsysMgr singleton accessor at SDRAM 0x8001ef30)
 * unit: hardware
 * @end */
IoPortBSubsysMgr *io_port_b_subsys_mgr_get_instance(void)
{
    if (iRam8001ef38 == 0) {
        iRam8001ef38 = 1;
        io_port_b_subsys_mgr_new((IoPortBSubsysMgr *)(void *)0x8001ef30/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fd1c/*SDRAM*/);
    }
    return (IoPortBSubsysMgr *)(void *)0x8001ef30/*SDRAM*/;
}

/* @k10d initialize_subobject_with_params_1044192a @ 0x1044192a
 * name: verified (IoPortBSubsysMgr vslot[2]: build port 0x67/0x64 config and init cls_105a0c1c)
 * unit: hardware
 * @end */
uint32_t io_port_b_subsys_mgr_init_driver(IoPortBSubsysMgr *self)
{
    SerialBaudTimerCfg cfg;
    ServiceBase *drv;
    uint32_t ret = 0U;

    serial_baud_timer_cfg_new(&cfg);
    cfg.ctrl_reg = (volatile uint8_t *)0x67U;
    cfg.reload_reg = (volatile uint16_t *)0x64U;
    cfg.irq_id = 0x0dU;
    cfg.service_id = 0xb3;

    drv = (ServiceBase *)(void *)serial_baud_timer_new((SerialBaudTimerDriver *)0, &cfg);
    self->driver = drv;
    if (drv != (ServiceBase *)0) {
        ret = drv_vcall_init(drv);
    }
    serial_baud_timer_cfg_delete(&cfg, 2U);
    return ret;
}

/* @k10d release_child_object_if_present @ 0x10441994
 * name: verified (IoPortBSubsysMgr vslot[3]: start owned I/O port driver)
 * unit: hardware
 * @end */
uint32_t io_port_b_subsys_mgr_start_driver(IoPortBSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_start(self->driver);
    }
    return 1U;
}

/* @k10d destroy_member_and_null @ 0x104419ba
 * name: verified (IoPortBSubsysMgr vslot[4]: stop, delete, and clear owned I/O port driver)
 * unit: hardware
 * @end */
void io_port_b_subsys_mgr_stop_driver(IoPortBSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_stop(self->driver);
        if (self->driver != (ServiceBase *)0) {
            drv_vcall_delete(self->driver, 3U);
        }
    }
    self->driver = (ServiceBase *)0;
}

/* @k10d cls_105a0c74_new @ 0x10441a04
 * name: verified (IoPortBSubsysMgr ctor; SubsystemBase + NULL driver slot, vtable 0x105a0c74)
 * unit: hardware
 * @end */
IoPortBSubsysMgr *io_port_b_subsys_mgr_new(IoPortBSubsysMgr *self)
{
    if ((self != (IoPortBSubsysMgr *)0) ||
        (self = (IoPortBSubsysMgr *)heap_alloc((void *)sizeof(IoPortBSubsysMgr)),
         self != (IoPortBSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a0c74/*ROM*/;
        self->driver = (ServiceBase *)0;
    }
    return self;
}

/* @k10d cls_105a0c74_delete @ 0x10441a3e
 * name: verified (IoPortBSubsysMgr deleting dtor; stops driver and destroys SubsystemBase)
 * unit: hardware
 * @end */
void io_port_b_subsys_mgr_delete(IoPortBSubsysMgr *self, uint32_t flags)
{
    if (self != (IoPortBSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a0c74/*ROM*/;
        io_port_b_subsys_mgr_stop_driver(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
