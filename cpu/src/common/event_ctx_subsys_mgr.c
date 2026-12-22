#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "mode_ctx_mgr_114.h"
#include "event_ctx_mgr_119.h"
#include "object_base.h"
#include "event_ctx_subsys_mgr.h"
#include "mode_ctrl_subsys_mgr.h"
#include "media_drive_mgr.h"
#include "battery_monitor.h"
#include "top_lcd_ctrl.h"
#include "top_lcd_subsystem.h"
#include "cpucom_mgr.h"
#include "screen_manager_holder.h"
#include "screen_manager.h"
#include "rtos_task.h"
#include "event_state_router.h"
#include "io_ctrl_helpers.h"
#include "imaging_ctx_ops.h"
#include "shooting_mode_ctx_ops.h"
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

static inline void vcall_delete_at_offset(void *obj, uint32_t vt_off, uint32_t flags)
{
    vtbl_entry *vt = *(vtbl_entry **)((uint8_t *)obj + vt_off);
    vt[1].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[1].adj, flags);
}

/* @k10d get_or_init_singleton_10433180 @ 0x10433180
 * name: verified (EventCtxSubsysMgr singleton accessor at SDRAM 0x8001e25c)
 * unit: common
 * @end */
EventCtxSubsysMgr *event_ctx_subsys_mgr_get_instance(void)
{
    if (_DAT_8001e29c/*SDRAM*/ == 0U) {
        _DAT_8001e29c/*SDRAM*/ = 1U;
        event_ctx_subsys_mgr_new((EventCtxSubsysMgr *)(void *)0x8001e25c/*SDRAM*/);
        prepend_to_singly_linked_list((uint32_t *)(void *)0x8000fc68/*SDRAM*/);
    }
    return (EventCtxSubsysMgr *)(void *)0x8001e25c/*SDRAM*/;
}

/* @k10d ec_init_build_graph @ 0x104331b2
 * name: verified (EventCtxSubsysMgr vslot[2]: build and wire event-context object graph)
 * unit: common
 * @end */
void event_ctx_subsys_mgr_init_graph(EventCtxSubsysMgr *self)
{
    void *ec_obj;
    ModeCtrlSubsysMgr *mode_mgr;
    void *mode_ctrl;
    void *listener_4;
    void *sink_1c;
    ScreenManagerHolder *scr_holder;
    CpucomMgr *cpucom;
    TopLcdSubsystem *top_lcd;
    TopLcdCtrl *lcd_ctrl;
    void *obj;
    uint32_t i;

    ec_obj = heap_alloc((void *)0xa8);
    if (ec_obj != (void *)0) {
        cls_1059f088_new((uint32_t *)ec_obj);
    }
    self->event_ctx = ec_obj;

    mode_mgr = mode_ctrl_subsys_mgr_get_instance();
    mode_ctrl = (void *)mode_mgr->mode_ctrl;
    listener_4 = (self->event_ctx != (void *)0) ? (void *)((uint8_t *)self->event_ctx + 4) : (void *)0;
    set_pointer_if_null(mode_ctrl, listener_4);

    self->list_nodes[2] = (void *)cls_1059ef7c_new((cls_1059ef7c *)0, 2U, (uint32_t)(uintptr_t)mode_ctrl);
    self->list_nodes[0] = (void *)cls_1059ef7c_new((cls_1059ef7c *)0, 0U, 0U);
    self->list_nodes[1] = (void *)cls_1059ef7c_new((cls_1059ef7c *)0, 1U, 0U);
    self->list_nodes[3] = (void *)cls_1059ef7c_new((cls_1059ef7c *)0, 3U, 0U);
    self->list_nodes[4] = (void *)cls_1059ef7c_new((cls_1059ef7c *)0, 4U, 0U);

    self->slot_nodes[2] = (void *)(uintptr_t)cls_1059ef8c_new((cls_1059ef8c *)0, 2U, 0U);
    self->slot_nodes[0] = (void *)(uintptr_t)cls_1059ef8c_new((cls_1059ef8c *)0, 0U, 0U);
    self->slot_nodes[1] = (void *)(uintptr_t)cls_1059ef8c_new((cls_1059ef8c *)0, 1U, 0U);
    self->slot_nodes[3] = (void *)(uintptr_t)cls_1059ef8c_new((cls_1059ef8c *)0, 3U, 0U);

    scr_holder = screen_mgr_holder_get_instance();
    sink_1c = (self->event_ctx != (void *)0) ? (void *)((uint8_t *)self->event_ctx + 0x1c) : (void *)0;
    screen_mgr_add_input_sink(*(ScreenManager **)((uint8_t *)scr_holder + 4), (int)(uintptr_t)sink_1c);

    cpucom = cpucom_mgr_get_instance();
    listener_4 = (self->event_ctx != (void *)0) ? (void *)((uint8_t *)self->event_ctx + 4) : (void *)0;
    *(uint32_t *)(*(uint8_t **)((uint8_t *)cpucom + 4) + 0x134) = (uint32_t)(uintptr_t)listener_4;

    obj = heap_alloc((void *)0x40);
    self->mode_helper = obj;
    if (obj != (void *)0) {
        cls_105c1344_new((uint32_t *)obj);
        *(void **)((uint8_t *)obj + 0x28) = self->event_ctx;
        obj_vcall_slot2(self->mode_helper);
    }

    obj = heap_alloc((void *)0xd0);
    self->dispatcher = obj;
    if (obj != (void *)0) {
        cls_1059efac_new((uint32_t *)obj);
        *(void **)((uint8_t *)obj + 0xcc) = self->mode_helper;
        obj_vcall_slot2(self->dispatcher);
    }

    for (i = 0U; i < 5U; i++) {
        link_first_entry_in_list(self->dispatcher, (int *)self->list_nodes[i]);
    }
    for (i = 0U; i < 4U; i++) {
        register_first_entry_in_slot(self->dispatcher, (int *)self->slot_nodes[i]);
    }
    *(void **)((uint8_t *)self->event_ctx + 0x38) = self->dispatcher;

    top_lcd = top_lcd_subsystem_get_instance();
    lcd_ctrl = *(TopLcdCtrl **)((uint8_t *)top_lcd + 4);
    listener_4 = (self->event_ctx != (void *)0) ? (void *)((uint8_t *)self->event_ctx + 4) : (void *)0;
    top_lcd_ctrl_set_listener(lcd_ctrl, 0, (int)(uintptr_t)listener_4);
    top_lcd_ctrl_set_listener(lcd_ctrl, 1, (int)(uintptr_t)listener_4);
    top_lcd_ctrl_set_listener(lcd_ctrl, 3, (int)(uintptr_t)listener_4);
    *(TopLcdCtrl **)((uint8_t *)self->event_ctx + 0x34) = lcd_ctrl;
    battery_monitor_set_listener(*(BatteryMonitor **)((uint8_t *)top_lcd + 8), (int)(uintptr_t)listener_4);

    self->media_drive_mgr = media_drive_mgr_new((MediaDriveMgr *)0, 1);

    obj = heap_alloc((void *)0x40);
    self->card_task = obj;
    if (obj != (void *)0) {
        cls_105b979c_new((int *)obj);
        obj_vcall_slot2(obj);
    }

    obj = heap_alloc((void *)0x64);
    self->media_ctrl = obj;
    if (obj != (void *)0) {
        cls_1059f3b4_new((uint32_t *)obj);
        *(MediaDriveMgr **)((uint8_t *)obj + 0x5c) = self->media_drive_mgr;
        *(void **)((uint8_t *)self->media_ctrl + 0x60) = self->card_task;
        obj_vcall_slot2(self->media_ctrl);
    }

    *(void **)((uint8_t *)self->event_ctx + 0x30) = self->media_ctrl;
    obj_vcall_slot2(self->event_ctx);
}

/* @k10d ec_configure @ 0x10433542
 * name: verified (EventCtxSubsysMgr vslot[3]: start 5 active event-context members)
 * unit: common
 * @end */
void event_ctx_subsys_mgr_start(EventCtxSubsysMgr *self)
{
    if (self->dispatcher != (void *)0) {
        obj_vcall_slot3(self->dispatcher, 0U);
    }
    if (self->event_ctx != (void *)0) {
        obj_vcall_slot3(self->event_ctx, 0U);
    }
    if (self->media_ctrl != (void *)0) {
        obj_vcall_slot3(self->media_ctrl, 0U);
    }
    if (self->card_task != (void *)0) {
        obj_vcall_slot3(self->card_task, 0U);
    }
    if (self->mode_helper != (void *)0) {
        obj_vcall_slot3(self->mode_helper, 0U);
    }
}

/* @k10d destroy_member_objects_104335e0 @ 0x104335e0
 * name: verified (EventCtxSubsysMgr vslot[4]: stop and destroy all owned event-context objects)
 * unit: common
 * @end */
void event_ctx_subsys_mgr_stop(EventCtxSubsysMgr *self)
{
    uint32_t i;

    if (self->event_ctx != (void *)0) {
        obj_vcall_slot4(self->event_ctx);
        if (self->event_ctx != (void *)0) {
            obj_vcall_delete(self->event_ctx, 3U);
        }
    }
    self->event_ctx = (void *)0;

    if (self->dispatcher != (void *)0) {
        obj_vcall_slot4(self->dispatcher);
        if (self->dispatcher != (void *)0) {
            obj_vcall_delete(self->dispatcher, 3U);
        }
    }
    self->dispatcher = (void *)0;

    for (i = 0U; i < 5U; i++) {
        if (self->list_nodes[i] != (void *)0) {
            vcall_delete_at_offset(self->list_nodes[i], 0x10U, 3U);
        }
        self->list_nodes[i] = (void *)0;
    }
    for (i = 0U; i < 4U; i++) {
        if (self->slot_nodes[i] != (void *)0) {
            vcall_delete_at_offset(self->slot_nodes[i], 0x10U, 3U);
        }
        self->slot_nodes[i] = (void *)0;
    }

    if (self->card_task != (void *)0) {
        obj_vcall_slot4(self->card_task);
        if (self->card_task != (void *)0) {
            obj_vcall_delete(self->card_task, 3U);
        }
    }
    self->card_task = (void *)0;

    if (self->media_ctrl != (void *)0) {
        obj_vcall_slot4(self->media_ctrl);
        if (self->media_ctrl != (void *)0) {
            obj_vcall_delete(self->media_ctrl, 3U);
        }
    }
    self->media_ctrl = (void *)0;

    if (self->mode_helper != (void *)0) {
        obj_vcall_slot4(self->mode_helper);
        if (self->mode_helper != (void *)0) {
            obj_vcall_delete(self->mode_helper, 3U);
        }
    }
    self->mode_helper = (void *)0;

    if (self->media_drive_mgr != (MediaDriveMgr *)0) {
        vcall_delete_at_offset((void *)self->media_drive_mgr, 0x08U, 3U);
    }
    self->media_drive_mgr = (MediaDriveMgr *)0;
}

/* @k10d ec_start_diagnostics @ 0x10433876
 * name: verified (EventCtxSubsysMgr vslot[5]: launch RTOS tasks on dispatcher, event_ctx, card_task)
 * unit: common
 * @end */
void event_ctx_subsys_mgr_launch_tasks(EventCtxSubsysMgr *self)
{
    if (self->dispatcher != (void *)0) {
        rtos_task_start((RtosTask *)(void *)((uint8_t *)self->dispatcher + 4));
    }
    if (self->event_ctx != (void *)0) {
        rtos_task_start((RtosTask *)(void *)((uint8_t *)self->event_ctx + 8));
    }
    if (self->card_task != (void *)0) {
        rtos_task_start((RtosTask *)(void *)((uint8_t *)self->card_task + 4));
    }
}

/* @k10d cls_1059f284_new @ 0x104338b8
 * name: verified (EventCtxSubsysMgr ctor; SubsystemBase, vtable 0x1059f284)
 * unit: common
 * @end */
EventCtxSubsysMgr *event_ctx_subsys_mgr_new(EventCtxSubsysMgr *self)
{
    if ((self != (EventCtxSubsysMgr *)0) ||
        (self = (EventCtxSubsysMgr *)heap_alloc((void *)sizeof(EventCtxSubsysMgr)),
         self != (EventCtxSubsysMgr *)0)) {
        uint32_t i;
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(uintptr_t)&DAT_1059f284/*ROM*/;
        self->event_ctx = (void *)0;
        for (i = 0U; i < 5U; i++) {
            self->list_nodes[i] = (void *)0;
        }
        for (i = 0U; i < 4U; i++) {
            self->slot_nodes[i] = (void *)0;
        }
        self->dispatcher = (void *)0;
        self->media_ctrl = (void *)0;
        self->media_drive_mgr = (MediaDriveMgr *)0;
        self->card_task = (void *)0;
        self->mode_helper = (void *)0;
    }
    return self;
}

/* @k10d cls_1059f284_delete @ 0x10433930
 * name: verified (EventCtxSubsysMgr deleting dtor)
 * unit: common
 * @end */
void event_ctx_subsys_mgr_delete(EventCtxSubsysMgr *self, uint32_t flags)
{
    if (self != (EventCtxSubsysMgr *)0) {
        self->vtable = (uint32_t)(uintptr_t)&DAT_1059f284/*ROM*/;
        event_ctx_subsys_mgr_stop(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
