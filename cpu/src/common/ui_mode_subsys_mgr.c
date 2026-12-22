#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "ui_mode_subsys_mgr.h"
#include "rtos_task.h"

static inline void ui_vcall_slot2(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[2].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[2].adj, 0U);
}

static inline void ui_vcall_slot3(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[3].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[3].adj, 0U);
}

static inline void ui_vcall_slot4(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[4].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[4].adj);
}

static inline void ui_vcall_delete(void *obj, uint32_t flags)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[1].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[1].adj, flags);
}

/* @k10d get_or_create_sram_object_1039fa94 @ 0x1039fa94
 * name: verified (UiModeSubsysMgr singleton accessor at SDRAM 0x8001a780)
 * unit: common
 * @end */
UiModeSubsysMgr *ui_mode_subsys_mgr_get_instance(void)
{
    if (iRam8001a788 == 0) {
        iRam8001a788 = 1;
        ui_mode_subsys_mgr_new((UiModeSubsysMgr *)(void *)0x8001a780/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x800046ac/*SDRAM*/);
    }
    return (UiModeSubsysMgr *)(void *)0x8001a780/*SDRAM*/;
}

/* @k10d init_subobject_slot_one_1039fac6 @ 0x1039fac6
 * name: verified (UiModeSubsysMgr vslot[2]: alloc and init cls_10564150)
 * unit: common
 * @end */
void ui_mode_subsys_mgr_init(UiModeSubsysMgr *self)
{
    cls_10564150 *ctrl = (cls_10564150 *)heap_alloc((void *)0xdc);
    self->ui_ctrl = ctrl;
    if (ctrl != (cls_10564150 *)0) {
        cls_10564150_new(ctrl);
        ui_vcall_slot2((void *)ctrl);
    }
}

/* @k10d invoke_virtual_slot_3_on_member_1039fb08 @ 0x1039fb08
 * name: verified (UiModeSubsysMgr vslot[3]: start owned cls_10564150)
 * unit: common
 * @end */
uint32_t ui_mode_subsys_mgr_start(UiModeSubsysMgr *self)
{
    ui_vcall_slot3((void *)self->ui_ctrl);
    return 1U;
}

/* @k10d release_child_object_slot_1039fb26 @ 0x1039fb26
 * name: verified (UiModeSubsysMgr vslot[4]: stop and destroy owned cls_10564150)
 * unit: common
 * @end */
void ui_mode_subsys_mgr_stop(UiModeSubsysMgr *self)
{
    if (self->ui_ctrl != (cls_10564150 *)0) {
        ui_vcall_slot4((void *)self->ui_ctrl);
    }
    if (self->ui_ctrl != (cls_10564150 *)0) {
        ui_vcall_delete((void *)self->ui_ctrl, 3U);
    }
    self->ui_ctrl = (cls_10564150 *)0;
}

/* @k10d call_helper_with_offset_field_1039fb6c @ 0x1039fb6c
 * name: verified (UiModeSubsysMgr vslot[5]: launch RTOS task at ui_ctrl + 4)
 * unit: common
 * @end */
void ui_mode_subsys_mgr_launch_task(UiModeSubsysMgr *self)
{
    rtos_task_start((RtosTask *)(void *)((uint8_t *)self->ui_ctrl + 4));
}

/* @k10d cls_105642d8_new @ 0x1039fb80
 * name: verified (UiModeSubsysMgr ctor; SubsystemBase, vtable 0x105642d8)
 * unit: common
 * @end */
UiModeSubsysMgr *ui_mode_subsys_mgr_new(UiModeSubsysMgr *self)
{
    if ((self != (UiModeSubsysMgr *)0) ||
        (self = (UiModeSubsysMgr *)heap_alloc((void *)sizeof(UiModeSubsysMgr)),
         self != (UiModeSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105642d8/*ROM*/;
        self->ui_ctrl = (cls_10564150 *)0;
    }
    return self;
}

/* @k10d cls_105642d8_delete @ 0x1039fbba
 * name: verified (UiModeSubsysMgr deleting dtor)
 * unit: common
 * @end */
void ui_mode_subsys_mgr_delete(UiModeSubsysMgr *self, uint32_t flags)
{
    if (self != (UiModeSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105642d8/*ROM*/;
        if (self->ui_ctrl != (cls_10564150 *)0) {
            ui_vcall_delete((void *)self->ui_ctrl, 3U);
        }
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
