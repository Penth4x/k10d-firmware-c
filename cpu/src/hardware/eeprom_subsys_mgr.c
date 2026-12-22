#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "serial_baud_eeprom_drivers.h"
#include "object_base.h"
#include "eeprom_subsys_mgr.h"

static inline void drv_vcall_init(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[2].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[2].adj, 0U);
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

/* @k10d initialize_singleton_object_10444fc4 @ 0x10444fc4
 * name: verified (EepromSubsysMgr singleton accessor at SDRAM 0x8002ef8c)
 * unit: hardware
 * @end */
EepromSubsysMgr *eeprom_subsys_mgr_get_instance(void)
{
    if (_DAT_8002ef94/*SDRAM*/ == 0U) {
        _DAT_8002ef94/*SDRAM*/ = 1U;
        eeprom_subsys_mgr_new((EepromSubsysMgr *)(void *)0x8002ef8c/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fda8/*SDRAM*/);
    }
    return (EepromSubsysMgr *)(void *)0x8002ef8c/*SDRAM*/;
}

/* @k10d init_subobject_slot_one_10444ff6 @ 0x10444ff6
 * name: verified (EepromSubsysMgr vslot[2]: allocate and init cls_105a1648 EEPROM driver)
 * unit: hardware
 * @end */
void eeprom_subsys_mgr_init_driver(EepromSubsysMgr *self)
{
    RtcI2cDriver *drv = (RtcI2cDriver *)heap_alloc((void *)0x38);
    self->driver = (ServiceBase *)(void *)drv;
    if (drv != (RtcI2cDriver *)0) {
        rtc_i2c_driver_new(drv);
        drv_vcall_init(self->driver);
    }
}

/* @k10d invoke_virtual_slot_two_with_zero_10445038 @ 0x10445038
 * name: verified (EepromSubsysMgr vslot[3]: start owned EEPROM driver)
 * unit: hardware
 * @end */
uint32_t eeprom_subsys_mgr_start_driver(EepromSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_start(self->driver);
    }
    return 1U;
}

/* @k10d release_owned_object_1044505c @ 0x1044505c
 * name: verified (EepromSubsysMgr vslot[4]: stop, delete, and clear owned EEPROM driver)
 * unit: hardware
 * @end */
void eeprom_subsys_mgr_stop_driver(EepromSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_stop(self->driver);
        if (self->driver != (ServiceBase *)0) {
            drv_vcall_delete(self->driver, 3U);
        }
    }
    self->driver = (ServiceBase *)0;
}

/* @k10d cls_105a1698_new @ 0x104450a2
 * name: verified (EepromSubsysMgr ctor; SubsystemBase + NULL driver slot, vtable 0x105a1698)
 * unit: hardware
 * @end */
EepromSubsysMgr *eeprom_subsys_mgr_new(EepromSubsysMgr *self)
{
    if ((self != (EepromSubsysMgr *)0) ||
        (self = (EepromSubsysMgr *)heap_alloc((void *)sizeof(EepromSubsysMgr)),
         self != (EepromSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a1698/*ROM*/;
        self->driver = (ServiceBase *)0;
    }
    return self;
}

/* @k10d cls_105a1698_delete @ 0x104450dc
 * name: verified (EepromSubsysMgr deleting dtor; stops owned driver and destroys SubsystemBase)
 * unit: hardware
 * @end */
void eeprom_subsys_mgr_delete(EepromSubsysMgr *self, uint32_t flags)
{
    if (self != (EepromSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a1698/*ROM*/;
        eeprom_subsys_mgr_stop_driver(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
