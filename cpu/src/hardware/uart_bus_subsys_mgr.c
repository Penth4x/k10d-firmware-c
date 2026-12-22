#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "serial_dev2_driver.h"
#include "object_base.h"
#include "uart_bus_subsys_mgr.h"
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

/* @k10d get_or_create_singleton_object_10440164 @ 0x10440164
 * name: verified (UartBusSubsysMgr singleton accessor at SDRAM 0x8001ef04)
 * unit: hardware
 * @end */
UartBusSubsysMgr *uart_bus_subsys_mgr_get_instance(void)
{
    if (iRam8001ef0c == 0) {
        iRam8001ef0c = 1;
        uart_bus_subsys_mgr_new((UartBusSubsysMgr *)(void *)0x8001ef04/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fce0/*SDRAM*/);
    }
    return (UartBusSubsysMgr *)(void *)0x8001ef04/*SDRAM*/;
}

/* @k10d construct_subobject_from_param_table @ 0x10440196
 * name: verified (UartBusSubsysMgr vslot[2]: build 0x5c005000 config and init cls_105a0a84)
 * unit: hardware
 * @end */
uint32_t uart_bus_subsys_mgr_init_driver(UartBusSubsysMgr *self)
{
    uint32_t cfg[13];
    void *registry = (void *)service_registry_get_instance();
    ServiceBase *drv;
    uint32_t ret = 0U;

    serial_dev2_config_new((SerialDev2Config *)(void *)cfg);
    cfg[2]  = service_registry_lookup(registry, 0x0f);
    cfg[0]  = service_registry_lookup(registry, 0x3e);
    cfg[1]  = service_registry_lookup(registry, 0x3d);
    cfg[3]  = 0x5c005000U;
    cfg[4]  = 0x5c005001U;
    cfg[5]  = 0x5c005002U;
    cfg[6]  = 0x5c005004U;
    cfg[8]  = 0x5c005006U;
    cfg[7]  = 0x5c005007U;
    cfg[9]  = 0x5c005009U;
    cfg[10] = 0x5c00500aU;
    cfg[12] = 0x47U;
    cfg[11] = 0xb0U;

    drv = &serial_dev2_driver_new((SerialDev2Driver *)0, (const SerialDev2Config *)(const void *)cfg)->base.base;
    self->driver = drv;
    if (drv != (ServiceBase *)0) {
        ret = drv_vcall_init(drv);
    }
    serial_dev2_config_delete((SerialDev2Config *)(void *)cfg, 2U);
    return ret;
}

/* @k10d invoke_virtual_slot_two_1044027a @ 0x1044027a
 * name: verified (UartBusSubsysMgr vslot[3]: start owned serial driver)
 * unit: hardware
 * @end */
uint32_t uart_bus_subsys_mgr_start_driver(UartBusSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_start(self->driver);
    }
    return 1U;
}

/* @k10d release_member_and_clear @ 0x104402a0
 * name: verified (UartBusSubsysMgr vslot[4]: stop, delete, and clear owned serial driver)
 * unit: hardware
 * @end */
void uart_bus_subsys_mgr_stop_driver(UartBusSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_stop(self->driver);
        if (self->driver != (ServiceBase *)0) {
            drv_vcall_delete(self->driver, 3U);
        }
    }
    self->driver = (ServiceBase *)0;
}

/* @k10d cls_105a0adc_new @ 0x104402ea
 * name: verified (UartBusSubsysMgr ctor; SubsystemBase + NULL driver slot, vtable 0x105a0adc)
 * unit: hardware
 * @end */
UartBusSubsysMgr *uart_bus_subsys_mgr_new(UartBusSubsysMgr *self)
{
    if ((self != (UartBusSubsysMgr *)0) ||
        (self = (UartBusSubsysMgr *)heap_alloc((void *)sizeof(UartBusSubsysMgr)),
         self != (UartBusSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a0adc/*ROM*/;
        self->driver = (ServiceBase *)0;
    }
    return self;
}

/* @k10d cls_105a0adc_delete @ 0x10440324
 * name: verified (UartBusSubsysMgr deleting dtor; stops driver and destroys SubsystemBase)
 * unit: hardware
 * @end */
void uart_bus_subsys_mgr_delete(UartBusSubsysMgr *self, uint32_t flags)
{
    if (self != (UartBusSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a0adc/*ROM*/;
        uart_bus_subsys_mgr_stop_driver(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
