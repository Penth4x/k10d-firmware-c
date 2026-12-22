#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "display_channel_manager.h"
#include "object_base.h"
#include "img_proc_subsys_mgr.h"
#include "img_pipeline_subsys_mgr.h"
#include "ae_metering_sensor_ops.h"
#include "rtos_task.h"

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

/* @k10d get_or_init_singleton_object_10516bf2 @ 0x10516bf2
 * name: verified (ImgPipelineSubsysMgr singleton accessor at SDRAM 0x8005a118)
 * unit: hardware
 * @end */
ImgPipelineSubsysMgr *img_pipeline_subsys_mgr_get_instance(void)
{
    if (_DAT_8005a128/*SDRAM*/ == 0U) {
        _DAT_8005a128/*SDRAM*/ = 1U;
        img_pipeline_subsys_mgr_new((ImgPipelineSubsysMgr *)(void *)0x8005a118/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x80013344/*SDRAM*/);
    }
    return (ImgPipelineSubsysMgr *)(void *)0x8005a118/*SDRAM*/;
}

/* @k10d init_object_with_two_subobjects @ 0x10516c24
 * name: verified (ImgPipelineSubsysMgr vslot[2]: alloc buffer pool + cls_105d624c + wire capture_ctrl)
 * unit: hardware
 * @end */
void img_pipeline_subsys_mgr_init(ImgPipelineSubsysMgr *self)
{
    void *pool;
    uint8_t *ev_disp;
    void *ctrl;
    void *cap;

    pool = heap_alloc((void *)0x161d4);
    if (pool != (void *)0) {
        capture_ring_pool_new((CaptureRingPool *)pool);
    }
    self->buf_pool = pool;

    ev_disp = (uint8_t *)(uintptr_t)img_proc_subsys_mgr_get_instance();
    ctrl = heap_alloc((void *)0x358);
    self->pipeline_ctrl = ctrl;
    if (ctrl != (void *)0) {
        uint8_t *c = (uint8_t *)ctrl;
        cls_105d624c_new(ctrl);
        *(uint32_t *)(c + 0x34) = *(uint32_t *)(ev_disp + 0x14);
        *(uint32_t *)(c + 0x38) = *(uint32_t *)(ev_disp + 0x0c);
        *(uint32_t *)(c + 0x3c) = *(uint32_t *)(ev_disp + 0x3c);
        *(uint32_t *)(c + 0x40) = *(uint32_t *)(ev_disp + 0x20);
        *(uint32_t *)(c + 0x44) = *(uint32_t *)(ev_disp + 0x4c);
        *(void **)(c + 0x58)    = self->buf_pool;
        *(uint32_t *)(c + 0x48) = *(uint32_t *)(ev_disp + 0x18);
        *(uint32_t *)(c + 0x4c) = *(uint32_t *)(ev_disp + 0x64);
        *(uint32_t *)(c + 0x50) = *(uint32_t *)(ev_disp + 0x04);
        *(uint32_t *)(c + 0x54) = *(uint32_t *)(ev_disp + 0x34);
        *(uint32_t *)(c + 0x5c) = *(uint32_t *)(ev_disp + 0x68);
        *(uint32_t *)(c + 0x60) = *(uint32_t *)(ev_disp + 0x54);
        *(uint32_t *)(c + 0x64) = *(uint32_t *)(ev_disp + 0x7c);
    }

    cap = (void *)(uintptr_t)get_or_create_singleton_object_1050b118();
    self->capture_ctrl = cap;
    {
        uint8_t *cp = (uint8_t *)cap;
        *(void **)(cp + 0x2c)    = self->buf_pool;
        *(void **)(cp + 0x28)    = self->pipeline_ctrl;
        *(uint32_t *)(cp + 0x30) = *(uint32_t *)(ev_disp + 0x0c);
        *(uint32_t *)(cp + 0x34) = *(uint32_t *)(ev_disp + 0x3c);
        *(uint32_t *)(cp + 0x38) = *(uint32_t *)(ev_disp + 0x20);
        *(uint32_t *)(cp + 0x3c) = *(uint32_t *)(ev_disp + 0x4c);
        *(uint32_t *)(cp + 0x40) = *(uint32_t *)(ev_disp + 0x18);
        *(uint32_t *)(cp + 0x44) = *(uint32_t *)(ev_disp + 0x64);
        *(uint32_t *)(cp + 0x48) = *(uint32_t *)(ev_disp + 0x04);
        *(uint32_t *)(cp + 0x4c) = *(uint32_t *)(ev_disp + 0x34);
        *(uint32_t *)(cp + 0x50) = *(uint32_t *)(ev_disp + 0x54);
        *(uint32_t *)(cp + 0x54) = *(uint32_t *)(ev_disp + 0x50);
    }

    if (self->pipeline_ctrl != (void *)0) {
        obj_vcall_slot2(self->pipeline_ctrl);
    }
    obj_vcall_slot2(self->capture_ctrl);
}

/* @k10d invoke_virtual_slot_3_on_two_members_10516ddc @ 0x10516ddc
 * name: verified (ImgPipelineSubsysMgr vslot[3]: start pipeline_ctrl + capture_ctrl)
 * unit: hardware
 * @end */
uint32_t img_pipeline_subsys_mgr_start(ImgPipelineSubsysMgr *self)
{
    obj_vcall_slot3(self->pipeline_ctrl, 0U);
    obj_vcall_slot3(self->capture_ctrl, 0U);
    return 1U;
}

/* @k10d release_two_child_objects_10516e16 @ 0x10516e16
 * name: verified (ImgPipelineSubsysMgr vslot[4]: stop pipeline_ctrl + capture_ctrl, free buf_pool)
 * unit: hardware
 * @end */
void img_pipeline_subsys_mgr_stop(ImgPipelineSubsysMgr *self)
{
    if (self->pipeline_ctrl != (void *)0) {
        obj_vcall_slot4(self->pipeline_ctrl);
    }
    if (self->pipeline_ctrl != (void *)0) {
        obj_vcall_delete(self->pipeline_ctrl, 3U);
    }
    self->pipeline_ctrl = (void *)0;

    capture_ring_pool_delete((CaptureRingPool *)self->buf_pool, 3U);
    self->buf_pool = (void *)0;

    if (self->capture_ctrl != (void *)0) {
        obj_vcall_slot4(self->capture_ctrl);
    }
    self->capture_ctrl = (void *)0;
}

/* @k10d call_two_offsets_on_two_members @ 0x10516e8c
 * name: verified (ImgPipelineSubsysMgr vslot[5]: launch RTOS tasks on pipeline_ctrl + capture_ctrl)
 * unit: hardware
 * @end */
void img_pipeline_subsys_mgr_launch_tasks(ImgPipelineSubsysMgr *self)
{
    rtos_task_start((RtosTask *)(void *)((uint8_t *)self->pipeline_ctrl + 0x14));
    rtos_task_start((RtosTask *)(void *)((uint8_t *)self->capture_ctrl + 0x0c));
}

/* @k10d cls_105d6450_new @ 0x10516eb6
 * name: verified (ImgPipelineSubsysMgr ctor; SubsystemBase, vtable 0x105d6450)
 * unit: hardware
 * @end */
ImgPipelineSubsysMgr *img_pipeline_subsys_mgr_new(ImgPipelineSubsysMgr *self)
{
    if ((self != (ImgPipelineSubsysMgr *)0) ||
        (self = (ImgPipelineSubsysMgr *)heap_alloc((void *)sizeof(ImgPipelineSubsysMgr)),
         self != (ImgPipelineSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(uintptr_t)&DAT_105d6450/*ROM*/;
        self->pipeline_ctrl = (void *)0;
        self->buf_pool = (void *)0;
        self->capture_ctrl = (void *)0;
    }
    return self;
}

/* @k10d cls_105d6450_delete @ 0x10516ef8
 * name: verified (ImgPipelineSubsysMgr deleting dtor)
 * unit: hardware
 * @end */
void img_pipeline_subsys_mgr_delete(ImgPipelineSubsysMgr *self, uint32_t flags)
{
    if (self != (ImgPipelineSubsysMgr *)0) {
        self->vtable = (uint32_t)(uintptr_t)&DAT_105d6450/*ROM*/;
        if (self->pipeline_ctrl != (void *)0) {
            obj_vcall_delete(self->pipeline_ctrl, 3U);
        }
        capture_ring_pool_delete((CaptureRingPool *)self->buf_pool, 3U);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
