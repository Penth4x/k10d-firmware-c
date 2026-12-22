#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "display_engine_subsys_mgr.h"
#include "lcd_timing_driver.h"
#include "osd_layer_regs_driver.h"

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

/* @k10d initialize_singleton_object_10445b64 @ 0x10445b64
 * name: verified (DisplayEngineSubsysMgr singleton accessor at SDRAM 0x8002ef98)
 * unit: hardware
 * @end */
DisplayEngineSubsysMgr *display_engine_subsys_mgr_get_instance(void)
{
    if (_DAT_8002efa4/*SDRAM*/ == 0U) {
        _DAT_8002efa4/*SDRAM*/ = 1U;
        display_engine_subsys_mgr_new((DisplayEngineSubsysMgr *)(void *)0x8002ef98/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fdbc/*SDRAM*/);
    }
    return (DisplayEngineSubsysMgr *)(void *)0x8002ef98/*SDRAM*/;
}

/* @k10d initialize_dual_object_members @ 0x10445b96
 * name: verified (DisplayEngineSubsysMgr vslot[2]: allocate, register IDs 0xa2/0xa3, init display drivers)
 * unit: hardware
 * @end */
void display_engine_subsys_mgr_init_drivers(DisplayEngineSubsysMgr *self)
{
    LcdTimingDriver *eng = (LcdTimingDriver *)heap_alloc((void *)sizeof(LcdTimingDriver));
    uint32_t ok = 0U;

    if (eng != (LcdTimingDriver *)0) {
        lcd_timing_driver_new(eng);
    }
    self->engine_drv = (ServiceBase *)(void *)eng;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)eng, 0xa2);
    if (self->engine_drv != (ServiceBase *)0) {
        ok = drv_vcall_init(self->engine_drv);
    }
    if (ok != 0U) {
        OsdLayerRegsDriver *lyr = (OsdLayerRegsDriver *)heap_alloc((void *)sizeof(OsdLayerRegsDriver));
        if (lyr != (OsdLayerRegsDriver *)0) {
            osd_layer_regs_driver_new(lyr);
        }
        self->layer_drv = (ServiceBase *)(void *)lyr;
        irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)lyr, 0xa3);
        if (self->layer_drv != (ServiceBase *)0) {
            drv_vcall_init(self->layer_drv);
        }
    }
}

/* @k10d invoke_virtual_slot_two_on_two_members_10445c30 @ 0x10445c30
 * name: verified (DisplayEngineSubsysMgr vslot[3]: start display engine and layer drivers)
 * unit: hardware
 * @end */
uint32_t display_engine_subsys_mgr_start_drivers(DisplayEngineSubsysMgr *self)
{
    if (self->engine_drv != (ServiceBase *)0) {
        drv_vcall_start(self->engine_drv);
    }
    if (self->layer_drv != (ServiceBase *)0) {
        drv_vcall_start(self->layer_drv);
    }
    return 1U;
}

/* @k10d release_two_member_objects_10445c76 @ 0x10445c76
 * name: verified (DisplayEngineSubsysMgr vslot[4]: stop, delete, and clear display engine and layer drivers)
 * unit: hardware
 * @end */
void display_engine_subsys_mgr_stop_drivers(DisplayEngineSubsysMgr *self)
{
    if (self->engine_drv != (ServiceBase *)0) {
        drv_vcall_stop(self->engine_drv);
    }
    if (self->engine_drv != (ServiceBase *)0) {
        drv_vcall_delete(self->engine_drv, 3U);
    }
    self->engine_drv = (ServiceBase *)0;

    if (self->layer_drv != (ServiceBase *)0) {
        drv_vcall_stop(self->layer_drv);
    }
    if (self->layer_drv != (ServiceBase *)0) {
        drv_vcall_delete(self->layer_drv, 3U);
    }
    self->layer_drv = (ServiceBase *)0;
}

/* @k10d cls_105a1718_new @ 0x10445cf4
 * name: verified (DisplayEngineSubsysMgr ctor; SubsystemBase + 2 NULL driver slots, vtable 0x105a1718)
 * unit: hardware
 * @end */
DisplayEngineSubsysMgr *display_engine_subsys_mgr_new(DisplayEngineSubsysMgr *self)
{
    if ((self != (DisplayEngineSubsysMgr *)0) ||
        (self = (DisplayEngineSubsysMgr *)heap_alloc((void *)sizeof(DisplayEngineSubsysMgr)),
         self != (DisplayEngineSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a1718/*ROM*/;
        self->engine_drv = (ServiceBase *)0;
        self->layer_drv = (ServiceBase *)0;
    }
    return self;
}

/* @k10d cls_105a1718_delete @ 0x10445d32
 * name: verified (DisplayEngineSubsysMgr deleting dtor; stops owned drivers and destroys SubsystemBase)
 * unit: hardware
 * @end */
void display_engine_subsys_mgr_delete(DisplayEngineSubsysMgr *self, uint32_t flags)
{
    if (self != (DisplayEngineSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a1718/*ROM*/;
        display_engine_subsys_mgr_stop_drivers(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
