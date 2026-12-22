#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "shooting_mode_ctrl.h"
#include "object_base.h"
#include "img_proc_subsys_mgr.h"
#include "mode_ctrl_subsys_mgr.h"
#include "ui_mode_subsys_mgr.h"
#include "img_pipeline_subsys_mgr.h"
#include "rtos_task.h"
#include "event_node_ops_b.h"

static inline void obj_vcall_slot2(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[2].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[2].adj, 0U);
}

static inline void obj_vcall_slot3(void *obj, uint32_t arg)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[3].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[3].adj, arg);
}

static inline void obj_vcall_slot4(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[4].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[4].adj);
}

static inline void obj_vcall_slot5(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[5].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[5].adj);
}

static inline void obj_vcall_delete(void *obj, uint32_t flags)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[1].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[1].adj, flags);
}

/* @k10d get_or_create_singleton_104e7b68 @ 0x104e7b68
 * name: verified (ModeCtrlSubsysMgr singleton accessor at SDRAM 0x80059f4c)
 * unit: common
 * @end */
ModeCtrlSubsysMgr *mode_ctrl_subsys_mgr_get_instance(void)
{
    if (_DAT_80059f58/*SDRAM*/ == 0U) {
        _DAT_80059f58/*SDRAM*/ = 1U;
        mode_ctrl_subsys_mgr_new((ModeCtrlSubsysMgr *)(void *)0x80059f4c/*SDRAM*/);
        prepend_to_singly_linked_list((uint32_t *)(void *)0x80010c44/*SDRAM*/);
    }
    return (ModeCtrlSubsysMgr *)(void *)0x80059f4c/*SDRAM*/;
}

/* @k10d init_two_heap_objects_104e7b9a @ 0x104e7b9a
 * name: verified (ModeCtrlSubsysMgr vslot[2]: alloc and wire cls_105c1610 + cls_1059c10c)
 * unit: common
 * @end */
void mode_ctrl_subsys_mgr_init(ModeCtrlSubsysMgr *self)
{
    uint8_t *ev_disp = (uint8_t *)(uintptr_t)img_proc_subsys_mgr_get_instance();
    ImgPipelineSubsysMgr *pipe_mgr = img_pipeline_subsys_mgr_get_instance();
    void *helper;
    cls_1059c10c *ctrl;

    helper = heap_alloc((void *)0x190);
    self->mode_helper = helper;
    if (helper != (void *)0) {
        cls_105c1610_new(helper);
        *(void **)((uint8_t *)helper + 0x30) = pipe_mgr->buf_pool;
        *(void **)((uint8_t *)self->mode_helper + 0x2c) = pipe_mgr->pipeline_ctrl;
        *(void **)((uint8_t *)self->mode_helper + 0x34) = pipe_mgr->capture_ctrl;
    }

    ctrl = (cls_1059c10c *)heap_alloc((void *)0x15d4);
    self->mode_ctrl = ctrl;
    if (ctrl != (cls_1059c10c *)0) {
        smc_new((ShootingModeCtrl *)(void *)ctrl);
        ctrl->field_0x4c = *(uint32_t *)(ev_disp + 0x6c);
        *(void **)((uint8_t *)self->mode_ctrl + 0x50) = pipe_mgr->pipeline_ctrl;
        *(void **)((uint8_t *)self->mode_ctrl + 0x54) = pipe_mgr->buf_pool;
        *(void **)((uint8_t *)self->mode_ctrl + 0x58) = self->mode_helper;
        *(uint32_t *)((uint8_t *)self->mode_ctrl + 0x5c) = *(uint32_t *)(ev_disp + 0x74);
        obj_vcall_slot2((void *)self->mode_ctrl);
    }

    if (self->mode_helper != (void *)0) {
        *(cls_1059c10c **)((uint8_t *)self->mode_helper + 0x38) = self->mode_ctrl;
        obj_vcall_slot2(self->mode_helper);
    }

    obj_vcall_slot2((void *)ui_mode_subsys_mgr_get_instance());
}

/* @k10d invoke_virtual_slot_two_on_three_objects @ 0x104e7cac
 * name: verified (ModeCtrlSubsysMgr vslot[3]: start mode_ctrl, mode_helper, and UI mode singleton)
 * unit: common
 * @end */
uint32_t mode_ctrl_subsys_mgr_start(ModeCtrlSubsysMgr *self, uint32_t arg)
{
    obj_vcall_slot3((void *)self->mode_ctrl, 0U);
    obj_vcall_slot3(self->mode_helper, 0U);
    obj_vcall_slot3((void *)ui_mode_subsys_mgr_get_instance(), arg);
    return 1U;
}

/* @k10d release_two_child_objects_104e7d02 @ 0x104e7d02
 * name: verified (ModeCtrlSubsysMgr vslot[4]: stop and destroy mode_ctrl + mode_helper)
 * unit: common
 * @end */
void mode_ctrl_subsys_mgr_stop(ModeCtrlSubsysMgr *self)
{
    if (self->mode_ctrl != (cls_1059c10c *)0) {
        obj_vcall_slot4((void *)self->mode_ctrl);
    }
    if (self->mode_ctrl != (cls_1059c10c *)0) {
        obj_vcall_delete((void *)self->mode_ctrl, 3U);
    }
    self->mode_ctrl = (cls_1059c10c *)0;

    if (self->mode_helper != (void *)0) {
        obj_vcall_slot4(self->mode_helper);
    }
    if (self->mode_helper != (void *)0) {
        obj_vcall_delete(self->mode_helper, 3U);
    }
    self->mode_helper = (void *)0;

    obj_vcall_slot4((void *)ui_mode_subsys_mgr_get_instance());
}

/* @k10d release_two_resources_and_notify @ 0x104e7d9a
 * name: verified (ModeCtrlSubsysMgr vslot[5]: launch RTOS tasks on mode_ctrl, mode_helper, UI mode)
 * unit: common
 * @end */
void mode_ctrl_subsys_mgr_launch_tasks(ModeCtrlSubsysMgr *self)
{
    rtos_task_start((RtosTask *)(void *)((uint8_t *)self->mode_ctrl + 0x1c));
    rtos_task_start((RtosTask *)(void *)((uint8_t *)self->mode_helper + 0x10));
    obj_vcall_slot5((void *)ui_mode_subsys_mgr_get_instance());
}

/* @k10d cls_105c14c8_new @ 0x104e7de0
 * name: verified (ModeCtrlSubsysMgr ctor; SubsystemBase, vtable 0x105c14c8)
 * unit: common
 * @end */
ModeCtrlSubsysMgr *mode_ctrl_subsys_mgr_new(ModeCtrlSubsysMgr *self)
{
    if (self == (ModeCtrlSubsysMgr *)0) {
        self = (ModeCtrlSubsysMgr *)heap_alloc((void *)sizeof(ModeCtrlSubsysMgr));
        if (self == (ModeCtrlSubsysMgr *)0) {
            return (ModeCtrlSubsysMgr *)0;
        }
    }
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
    self->vtable = (uint32_t)(uintptr_t)&DAT_105c14c8/*ROM*/;
    self->mode_ctrl = (cls_1059c10c *)0;
    self->mode_helper = (void *)0;
    return self;
}

/* @k10d cls_105c14c8_delete @ 0x104e7e1e
 * name: verified (ModeCtrlSubsysMgr deleting dtor)
 * unit: common
 * @end */
void mode_ctrl_subsys_mgr_delete(ModeCtrlSubsysMgr *self, uint32_t flags)
{
    if (self != (ModeCtrlSubsysMgr *)0) {
        self->vtable = (uint32_t)(uintptr_t)&DAT_105c14c8/*ROM*/;
        if (self->mode_ctrl != (cls_1059c10c *)0) {
            obj_vcall_delete((void *)self->mode_ctrl, 3U);
        }
        if (self->mode_helper != (void *)0) {
            obj_vcall_delete(self->mode_helper, 3U);
        }
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
