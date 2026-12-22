#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "serial_baud_eeprom_drivers.h"
#include "object_base.h"
#include "nor_flash_subsys_mgr.h"

static inline void drv_vcall_init(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[2].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[2].adj, 0U);
}

static inline uint32_t drv_vcall_start(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    return (uint32_t)vt[3].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[3].adj, 0U);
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

/* @k10d get_or_init_singleton_object_10444792 @ 0x10444792
 * name: verified (NorFlashSubsysMgr singleton accessor at SDRAM 0x8002ef80)
 * unit: hardware
 * @end */
NorFlashSubsysMgr *nor_flash_subsys_mgr_get_instance(void)
{
    if (_DAT_8002ef88/*SDRAM*/ == 0U) {
        _DAT_8002ef88/*SDRAM*/ = 1U;
        nor_flash_subsys_mgr_new((NorFlashSubsysMgr *)(void *)0x8002ef80/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fd94/*SDRAM*/);
    }
    return (NorFlashSubsysMgr *)(void *)0x8002ef80/*SDRAM*/;
}

/* @k10d initialize_subobject_slot_104447c4 @ 0x104447c4
 * name: verified (NorFlashSubsysMgr vslot[2]: allocate, register ID 0xa7, and init cls_105a13c8)
 * unit: hardware
 * @end */
uint32_t nor_flash_subsys_mgr_init_driver(NorFlashSubsysMgr *self)
{
    NorFlashIrqBase *drv = (NorFlashIrqBase *)heap_alloc((void *)0x10);
    if (drv != (NorFlashIrqBase *)0) {
        nor_flash_irq_base_new(drv);
    }
    self->driver = (ServiceBase *)(void *)drv;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)drv, 0xa7);
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_init(self->driver);
    }
    return 1U;
}

/* @k10d invoke_virtual_slot_two_10444818 @ 0x10444818
 * name: verified (NorFlashSubsysMgr vslot[3]: start owned NOR flash driver, returning status)
 * unit: hardware
 * @end */
uint32_t nor_flash_subsys_mgr_start_driver(NorFlashSubsysMgr *self)
{
    if (self->driver == (ServiceBase *)0) {
        return 0U;
    }
    return drv_vcall_start(self->driver);
}

/* @k10d release_owned_object_reference_10444840 @ 0x10444840
 * name: verified (NorFlashSubsysMgr vslot[4]: stop, delete, and clear owned NOR flash driver)
 * unit: hardware
 * @end */
void nor_flash_subsys_mgr_stop_driver(NorFlashSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_stop(self->driver);
        if (self->driver != (ServiceBase *)0) {
            drv_vcall_delete(self->driver, 3U);
        }
    }
    self->driver = (ServiceBase *)0;
}

/* @k10d cls_105a1418_new @ 0x10444886
 * name: verified (NorFlashSubsysMgr ctor; SubsystemBase + NULL driver slot, vtable 0x105a1418)
 * unit: hardware
 * @end */
NorFlashSubsysMgr *nor_flash_subsys_mgr_new(NorFlashSubsysMgr *self)
{
    if ((self != (NorFlashSubsysMgr *)0) ||
        (self = (NorFlashSubsysMgr *)heap_alloc((void *)sizeof(NorFlashSubsysMgr)),
         self != (NorFlashSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a1418/*ROM*/;
        self->driver = (ServiceBase *)0;
    }
    return self;
}

/* @k10d cls_105a1418_delete @ 0x104448c0
 * name: verified (NorFlashSubsysMgr deleting dtor; stops driver and destroys SubsystemBase)
 * unit: hardware
 * @end */
void nor_flash_subsys_mgr_delete(NorFlashSubsysMgr *self, uint32_t flags)
{
    if (self != (NorFlashSubsysMgr *)0) {
        nor_flash_subsys_mgr_stop_driver(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
