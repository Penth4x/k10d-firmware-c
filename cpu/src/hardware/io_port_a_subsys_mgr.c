#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "io_port_a_subsys_mgr.h"
#include "serial_ch_b94_driver.h"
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

/* @k10d get_or_create_singleton_object_104414a2 @ 0x104414a2
 * name: verified (IoPortASubsysMgr singleton accessor at SDRAM 0x8001ef24)
 * unit: hardware
 * @end */
IoPortASubsysMgr *io_port_a_subsys_mgr_get_instance(void)
{
    if (iRam8001ef2c == 0) {
        iRam8001ef2c = 1;
        io_port_a_subsys_mgr_new((IoPortASubsysMgr *)(void *)0x8001ef24/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fd08/*SDRAM*/);
    }
    return (IoPortASubsysMgr *)(void *)0x8001ef24/*SDRAM*/;
}

/* @k10d build_string_from_param_values @ 0x104414d4
 * name: verified (IoPortASubsysMgr vslot[2]: build port 0x60..0x66 config and init cls_105a0b94)
 * unit: hardware
 * @end */
uint32_t io_port_a_subsys_mgr_init_driver(IoPortASubsysMgr *self)
{
    SerialChB94Config cfg;
    void *registry = (void *)service_registry_get_instance();
    ServiceBase *drv;
    uint32_t ret = 0U;

    serial_ch_b94_config_new(&cfg);
    cfg.pin0       = (GpioPinDriver *)(void *)(uintptr_t)service_registry_lookup(registry, 0x37);
    cfg.pin1       = (GpioPinDriver *)(void *)(uintptr_t)service_registry_lookup(registry, 0x39);
    cfg.pin2       = (GpioPinDriver *)(void *)(uintptr_t)service_registry_lookup(registry, 0x3b);
    cfg.baud_timer = (void *)(uintptr_t)service_registry_lookup(registry, 0xb3);
    cfg.reg_smr    = (volatile uint8_t *)(uintptr_t)0x63U;
    cfg.reg_scr    = (volatile uint8_t *)(uintptr_t)0x62U;
    cfg.reg_sidr   = (volatile uint8_t *)(uintptr_t)0x61U;
    cfg.reg_ssr    = (volatile uint8_t *)(uintptr_t)0x60U;
    cfg.reg_escr   = (volatile uint8_t *)(uintptr_t)0x66U;
    cfg.tx_irq_id  = 0x0cU;
    cfg.rx_irq_id  = 0x0bU;
    cfg.service_id = 0xb2U;

    drv = (ServiceBase *)(void *)serial_ch_b94_driver_new((SerialChB94Driver *)0, &cfg);
    self->driver = drv;
    if (drv != (ServiceBase *)0) {
        ret = drv_vcall_init(drv);
    }
    serial_ch_b94_config_delete(&cfg, 2U);
    return ret;
}

/* @k10d invoke_virtual_slot_3_on_nested_object_10441598 @ 0x10441598
 * name: verified (IoPortASubsysMgr vslot[3]: start owned I/O port driver)
 * unit: hardware
 * @end */
uint32_t io_port_a_subsys_mgr_start_driver(IoPortASubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_start(self->driver);
    }
    return 1U;
}

/* @k10d release_owned_object_and_clear_slot @ 0x104415be
 * name: verified (IoPortASubsysMgr vslot[4]: stop, delete, and clear owned I/O port driver)
 * unit: hardware
 * @end */
void io_port_a_subsys_mgr_stop_driver(IoPortASubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_stop(self->driver);
        if (self->driver != (ServiceBase *)0) {
            drv_vcall_delete(self->driver, 3U);
        }
    }
    self->driver = (ServiceBase *)0;
}

/* @k10d cls_105a0bec_new @ 0x10441608
 * name: verified (IoPortASubsysMgr ctor; SubsystemBase + NULL driver slot, vtable 0x105a0bec)
 * unit: hardware
 * @end */
IoPortASubsysMgr *io_port_a_subsys_mgr_new(IoPortASubsysMgr *self)
{
    if ((self != (IoPortASubsysMgr *)0) ||
        (self = (IoPortASubsysMgr *)heap_alloc((void *)sizeof(IoPortASubsysMgr)),
         self != (IoPortASubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a0bec/*ROM*/;
        self->driver = (ServiceBase *)0;
    }
    return self;
}

/* @k10d cls_105a0bec_delete @ 0x10441642
 * name: verified (IoPortASubsysMgr deleting dtor; stops driver and destroys SubsystemBase)
 * unit: hardware
 * @end */
void io_port_a_subsys_mgr_delete(IoPortASubsysMgr *self, uint32_t flags)
{
    if (self != (IoPortASubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a0bec/*ROM*/;
        io_port_a_subsys_mgr_stop_driver(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
