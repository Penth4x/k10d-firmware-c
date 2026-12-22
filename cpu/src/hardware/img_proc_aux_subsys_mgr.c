#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "img_proc_aux_subsys_mgr.h"
#include "camera_mode_ops_c.h"
#include "camera_mode_ops_d.h"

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

/* @k10d get_or_create_sram_object_104ecffc @ 0x104ecffc
 * name: verified (ImgProcAuxSubsysMgr singleton accessor at SDRAM 0x80059ffc)
 * unit: hardware
 * @end */
ImgProcAuxSubsysMgr *img_proc_aux_subsys_mgr_get_instance(void)
{
    if (iRam8005a008 == 0) {
        iRam8005a008 = 1;
        img_proc_aux_subsys_mgr_new((ImgProcAuxSubsysMgr *)(void *)0x80059ffc/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x80010c9c/*SDRAM*/);
    }
    return (ImgProcAuxSubsysMgr *)(void *)0x80059ffc/*SDRAM*/;
}

/* @k10d init_two_heap_objects_104ed02e @ 0x104ed02e
 * name: verified (ImgProcAuxSubsysMgr vslot[2]: alloc and init cls_105c2b6c + cls_105c2de4)
 * unit: hardware
 * @end */
void img_proc_aux_subsys_mgr_init(ImgProcAuxSubsysMgr *self)
{
    void *obj;

    obj = heap_alloc((void *)0x3100);
    self->proc_a = obj;
    if (obj != (void *)0) {
        cls_105c2b6c_new((int *)obj);
        obj_vcall_slot2(obj);
    }

    obj = heap_alloc((void *)0x3140);
    self->proc_b = obj;
    if (obj != (void *)0) {
        cls_105c2de4_new((int *)obj);
        obj_vcall_slot2(obj);
    }
}

/* @k10d invoke_virtual_slot_3_on_two_members_104ed0aa @ 0x104ed0aa
 * name: verified (ImgProcAuxSubsysMgr vslot[3]: start proc_a + proc_b)
 * unit: hardware
 * @end */
uint32_t img_proc_aux_subsys_mgr_start(ImgProcAuxSubsysMgr *self)
{
    obj_vcall_slot3(self->proc_a, 0U);
    obj_vcall_slot3(self->proc_b, 0U);
    return 1U;
}

/* @k10d release_two_object_slots_104ed0e4 @ 0x104ed0e4
 * name: verified (ImgProcAuxSubsysMgr vslot[4]: stop and destroy proc_a + proc_b)
 * unit: hardware
 * @end */
void img_proc_aux_subsys_mgr_stop(ImgProcAuxSubsysMgr *self)
{
    if (self->proc_a != (void *)0) {
        obj_vcall_slot4(self->proc_a);
    }
    if (self->proc_a != (void *)0) {
        obj_vcall_delete(self->proc_a, 3U);
    }
    self->proc_a = (void *)0;

    if (self->proc_b != (void *)0) {
        obj_vcall_slot4(self->proc_b);
    }
    if (self->proc_b != (void *)0) {
        obj_vcall_delete(self->proc_b, 3U);
    }
    self->proc_b = (void *)0;
}

/* @k10d empty_virtual_slot5_104ed16e @ 0x104ed16e
 * name: verified (ImgProcAuxSubsysMgr vslot[5]: bare-ret no-op stub)
 * unit: hardware
 * @end */
uint32_t img_proc_aux_subsys_mgr_launch_noop(uint32_t self)
{
    return self;
}

/* @k10d cls_105c2b94_new @ 0x104ed170
 * name: verified (ImgProcAuxSubsysMgr ctor; SubsystemBase, vtable 0x105c2b94)
 * unit: hardware
 * @end */
ImgProcAuxSubsysMgr *img_proc_aux_subsys_mgr_new(ImgProcAuxSubsysMgr *self)
{
    if ((self != (ImgProcAuxSubsysMgr *)0) ||
        (self = (ImgProcAuxSubsysMgr *)heap_alloc((void *)sizeof(ImgProcAuxSubsysMgr)),
         self != (ImgProcAuxSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105c2b94/*ROM*/;
        self->proc_a = (void *)0;
        self->proc_b = (void *)0;
    }
    return self;
}

/* @k10d cls_105c2b94_delete @ 0x104ed1ae
 * name: verified (ImgProcAuxSubsysMgr deleting dtor)
 * unit: hardware
 * @end */
void img_proc_aux_subsys_mgr_delete(ImgProcAuxSubsysMgr *self, uint32_t flags)
{
    if (self != (ImgProcAuxSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105c2b94/*ROM*/;
        if (self->proc_a != (void *)0) {
            obj_vcall_delete(self->proc_a, 3U);
        }
        if (self->proc_b != (void *)0) {
            obj_vcall_delete(self->proc_b, 3U);
        }
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
