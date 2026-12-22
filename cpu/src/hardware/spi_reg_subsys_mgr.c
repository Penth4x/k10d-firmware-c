#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "spi_reg_subsys_mgr.h"
#include "spi_reg_driver.h"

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

/* @k10d get_or_init_sram_object_10443fc0 @ 0x10443fc0
 * name: verified (SpiRegSubsysMgr singleton accessor at SDRAM 0x8001ef74)
 * unit: hardware
 * @end */
SpiRegSubsysMgr *spi_reg_subsys_mgr_get_instance(void)
{
    if (_DAT_8001ef7c/*SDRAM*/ == 0U) {
        _DAT_8001ef7c/*SDRAM*/ = 1U;
        spi_reg_subsys_mgr_new((SpiRegSubsysMgr *)(void *)0x8001ef74/*SDRAM*/);
        prepend_to_singly_linked_list((uint32_t *)(void *)0x8000fd80/*SDRAM*/);
    }
    return (SpiRegSubsysMgr *)(void *)0x8001ef74/*SDRAM*/;
}

/* @k10d init_subobject_slot_one_10443ff2 @ 0x10443ff2
 * name: verified (SpiRegSubsysMgr vslot[2]: allocate and init cls_105a0f08 driver)
 * unit: hardware
 * @end */
void spi_reg_subsys_mgr_init_driver(SpiRegSubsysMgr *self)
{
    SpiRegDriver *drv = (SpiRegDriver *)heap_alloc((void *)sizeof(SpiRegDriver));
    self->driver = (ServiceBase *)(void *)drv;
    if (drv != (SpiRegDriver *)0) {
        spi_reg_driver_new(drv);
        drv_vcall_init(self->driver);
    }
}

/* @k10d invoke_virtual_slot_two_with_zero_10444034 @ 0x10444034
 * name: verified (SpiRegSubsysMgr vslot[3]: start owned SPI register driver)
 * unit: hardware
 * @end */
uint32_t spi_reg_subsys_mgr_start_driver(SpiRegSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_start(self->driver);
    }
    return 1U;
}

/* @k10d release_owned_member @ 0x10444058
 * name: verified (SpiRegSubsysMgr vslot[4]: stop, delete, and clear owned SPI register driver)
 * unit: hardware
 * @end */
void spi_reg_subsys_mgr_stop_driver(SpiRegSubsysMgr *self)
{
    if (self->driver != (ServiceBase *)0) {
        drv_vcall_stop(self->driver);
        if (self->driver != (ServiceBase *)0) {
            drv_vcall_delete(self->driver, 3U);
        }
    }
    self->driver = (ServiceBase *)0;
}

/* @k10d cls_105a0f58_new @ 0x1044409e
 * name: verified (SpiRegSubsysMgr ctor; SubsystemBase + NULL driver slot, vtable 0x105a0f58)
 * unit: hardware
 * @end */
SpiRegSubsysMgr *spi_reg_subsys_mgr_new(SpiRegSubsysMgr *self)
{
    if ((self != (SpiRegSubsysMgr *)0) ||
        (self = (SpiRegSubsysMgr *)heap_alloc((void *)sizeof(SpiRegSubsysMgr)),
         self != (SpiRegSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a0f58/*ROM*/;
        self->driver = (ServiceBase *)0;
    }
    return self;
}

/* @k10d cls_105a0f58_delete @ 0x104440d8
 * name: verified (SpiRegSubsysMgr deleting dtor; stops owned driver and destroys SubsystemBase)
 * unit: hardware
 * @end */
void spi_reg_subsys_mgr_delete(SpiRegSubsysMgr *self, uint32_t flags)
{
    if (self != (SpiRegSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a0f58/*ROM*/;
        spi_reg_subsys_mgr_stop_driver(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
