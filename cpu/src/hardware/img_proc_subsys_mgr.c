#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "param_event_handler_101.h"
#include "settings_entry_mgr_264.h"
#include "capture_param_mgr.h"
#include "sensor_sync_ctx.h"
#include "settings_buf_mgr_259.h"
#include "event_queue_mgr_285.h"
#include "prime_sensor_readout_ctrl.h"
#include "rgb_pipeline_controller.h"
#include "object_base.h"
#include "imgp_client.h"
#include "imgp_engine_scheduler.h"
#include "prime_pipeline_clients.h"
#include "display_channel_manager.h"
#include "img_proc_subsys_mgr.h"
#include "capture_sequence_ctrl.h"
#include "img_proc_aux_subsys_mgr.h"
#include "media_root_mgr.h"
#include "cpucom_mgr.h"
#include "cpucom_channel_mgr.h"
#include "rtos_task.h"
#include "ae_ev_offset_control_ops.h"
#include "keypad_gpio_driver_ops.h"
#include "shooting_sensor_cfg_ops.h"
#include "shooting_telemetry_ops.h"
#include "camera_mode_ops_d.h"
#include "ui_ctx_ops_b.h"

/* Member index helper: stock field_0xNN -> members[(0xNN - 4) / 4]. */
#define M_IDX(off) (((off) - 4U) >> 2)
#define M_PTR(self, off) ((self)->members[M_IDX(off)])

static inline void subobj_vcall_init(void *obj, uint32_t arg)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[2].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[2].adj, arg);
}

static inline void subobj_vcall_start(void *obj, uint32_t arg)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[3].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[3].adj, arg);
}

static inline void subobj_vcall_stop(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[4].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[4].adj);
}

static inline void subobj_vcall_launch(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[5].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[5].adj);
}

static inline void subobj_vcall_delete(void *obj, uint32_t flags)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[1].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[1].adj, flags);
}

/* Exact stock start order (0x104fbaa8): 4 core members, then ImgProcAuxSubsysMgr,
 * then 26 pipeline/task members (member 0x70 is data-only, not started). */
static const uint8_t kStartPreAux[4] = {
    M_IDX(0x14U), M_IDX(0x28U), M_IDX(0x48U), M_IDX(0x74U),
};

static const uint8_t kStartPostAux[26] = {
    M_IDX(0x08U), M_IDX(0x10U), M_IDX(0x1cU), M_IDX(0x24U), M_IDX(0x2cU),
    M_IDX(0x30U), M_IDX(0x6cU), M_IDX(0x38U), M_IDX(0x40U), M_IDX(0x5cU),
    M_IDX(0x60U), M_IDX(0x58U), M_IDX(0x78U), M_IDX(0x7cU), M_IDX(0x04U),
    M_IDX(0x0cU), M_IDX(0x3cU), M_IDX(0x20U), M_IDX(0x4cU), M_IDX(0x18U),
    M_IDX(0x64U), M_IDX(0x34U), M_IDX(0x44U), M_IDX(0x50U), M_IDX(0x54U),
    M_IDX(0x68U),
};

/* Exact stock stop/destroy order (0x104fbd66): 13 task members, then
 * ImgProcAuxSubsysMgr stop, then remaining 17 members (0x70 untouched). */
static const uint8_t kStopPreAux[13] = {
    M_IDX(0x7cU), M_IDX(0x68U), M_IDX(0x04U), M_IDX(0x0cU), M_IDX(0x3cU),
    M_IDX(0x20U), M_IDX(0x4cU), M_IDX(0x18U), M_IDX(0x64U), M_IDX(0x34U),
    M_IDX(0x44U), M_IDX(0x50U), M_IDX(0x54U),
};

static const uint8_t kStopPostAux[17] = {
    M_IDX(0x08U), M_IDX(0x10U), M_IDX(0x1cU), M_IDX(0x24U), M_IDX(0x2cU),
    M_IDX(0x30U), M_IDX(0x6cU), M_IDX(0x38U), M_IDX(0x40U), M_IDX(0x5cU),
    M_IDX(0x60U), M_IDX(0x58U), M_IDX(0x78U), M_IDX(0x74U), M_IDX(0x28U),
    M_IDX(0x48U), M_IDX(0x14U),
};

typedef struct LaunchTaskSpec {
    uint8_t member_idx;
    uint8_t task_off;
} LaunchTaskSpec;

/* Exact stock RTOS task launch order (0x104fc52a): 14 image-processing tasks. */
static const LaunchTaskSpec kLaunchTasks[14] = {
    { M_IDX(0x04U), 0x08U },
    { M_IDX(0x6cU), 0x10U },
    { M_IDX(0x0cU), 0x08U },
    { M_IDX(0x3cU), 0x08U },
    { M_IDX(0x20U), 0x08U },
    { M_IDX(0x4cU), 0x08U },
    { M_IDX(0x18U), 0x08U },
    { M_IDX(0x64U), 0x08U },
    { M_IDX(0x34U), 0x08U },
    { M_IDX(0x44U), 0x08U },
    { M_IDX(0x50U), 0x08U },
    { M_IDX(0x54U), 0x08U },
    { M_IDX(0x68U), 0x08U },
    { M_IDX(0x7cU), 0x04U },
};

/* @k10d get_or_create_singleton_object_104fb12e @ 0x104fb12e
 * name: verified (ImgProcSubsysMgr singleton accessor at SDRAM 0x8005a00c)
 * unit: hardware
 * @end */
ImgProcSubsysMgr *img_proc_subsys_mgr_get_instance(void)
{
    if (_DAT_8005a08c == 0) {
        _DAT_8005a08c = 1;
        img_proc_subsys_mgr_new((ImgProcSubsysMgr *)(void *)0x8005a00c/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x80010cc4/*SDRAM*/);
    }
    return (ImgProcSubsysMgr *)(void *)0x8005a00c/*SDRAM*/;
}

/* @k10d init_composite_object_members_104fb166 @ 0x104fb166
 * name: verified (ImgProcSubsysMgr vslot[2]: allocate, wire, and init all 31 sub-objects)
 * unit: hardware
 * @end */
void img_proc_subsys_mgr_init(ImgProcSubsysMgr *self, uint32_t mode_arg)
{
    void *obj;

    obj = heap_alloc((void *)0x120);
    M_PTR(self, 0x14U) = obj;
    if (obj != (void *)0) {
        aeev_cls_105d4190_new((int *)obj);
        subobj_vcall_init(obj, 0U);
    }

    obj = heap_alloc((void *)0x08);
    M_PTR(self, 0x28U) = obj;
    if (obj != (void *)0) {
        CpucomMgr *cm;
        cpucom_line_poll_subsys_new((CpucomLinePollSubsys *)obj);
        cm = cpucom_mgr_get_instance();
        *(uint32_t *)((uint8_t *)obj + 0x04) = *(uint32_t *)((uint8_t *)cm + 0x08);
        subobj_vcall_init(M_PTR(self, 0x28U), 0U);
    }

    obj = heap_alloc((void *)0x24);
    M_PTR(self, 0x48U) = obj;
    if (obj != (void *)0) {
        CpucomMgr *cm;
        uintptr_t ccm;
        cls_105d5104_new((uint32_t *)obj);
        cm = cpucom_mgr_get_instance();
        *(uint32_t *)((uint8_t *)obj + 0x18) = *(uint32_t *)((uint8_t *)cm + 0x08);
        ccm = (uintptr_t)cpucom_channel_mgr_get_instance();
        *(uint32_t *)((uint8_t *)M_PTR(self, 0x48U) + 0x14) = *(uint32_t *)(ccm + 0x1c);
        subobj_vcall_init(M_PTR(self, 0x48U), 0U);
    }

    obj = heap_alloc((void *)0x4c);
    M_PTR(self, 0x74U) = obj;
    if (obj != (void *)0) {
        cls_105c2e90_new((int *)obj);
        subobj_vcall_init(obj, 0U);
    }

    subobj_vcall_init((void *)img_proc_aux_subsys_mgr_get_instance(), mode_arg);

    obj = heap_alloc((void *)0x2c);
    M_PTR(self, 0x08U) = obj;
    if (obj != (void *)0) {
        cls_105c2e20_new(obj);
        *(void **)((uint8_t *)obj + 0x0c) = M_PTR(self, 0x14U);
        subobj_vcall_init(M_PTR(self, 0x08U), 0U);
    }

    obj = heap_alloc((void *)0x30);
    M_PTR(self, 0x10U) = obj;
    if (obj != (void *)0) {
        prime_sensor_readout_ctrl_new((PrimeSensorReadoutCtrl *)obj);
        *(void **)((uint8_t *)obj + 0x14) = M_PTR(self, 0x14U);
        subobj_vcall_init(M_PTR(self, 0x10U), 0U);
    }

    obj = heap_alloc((void *)sizeof(ImgpEngineScheduler));
    M_PTR(self, 0x1cU) = obj;
    if (obj != (void *)0) {
        ImgpEngineScheduler *sched = imgp_sched_new((ImgpEngineScheduler *)obj);
        sched->irq_ctrl = (uintptr_t)M_PTR(self, 0x14U);
        subobj_vcall_init(M_PTR(self, 0x1cU), 0U);
    }

    obj = heap_alloc((void *)0x44);
    M_PTR(self, 0x24U) = obj;
    if (obj != (void *)0) {
        cls_105d4c70_new(obj);
        *(void **)((uint8_t *)obj + 0x18) = M_PTR(self, 0x14U);
        subobj_vcall_init(M_PTR(self, 0x24U), 0U);
    }

    obj = heap_alloc((void *)0x2c);
    M_PTR(self, 0x2cU) = obj;
    if (obj != (void *)0) {
        prime_sensor_sync_sched_new((PrimeSensorSyncSched *)obj);
        *(void **)((uint8_t *)obj + 0x10) = M_PTR(self, 0x14U);
        subobj_vcall_init(M_PTR(self, 0x2cU), 0U);
    }

    {
        RgbPipelineController *rgb = (RgbPipelineController *)heap_alloc((void *)sizeof(RgbPipelineController));
        M_PTR(self, 0x30U) = (void *)rgb;
        if (rgb != (RgbPipelineController *)0) {
            rgb_pipeline_controller_new(rgb);
            rgb->parent_mgr = M_PTR(self, 0x14U);
            subobj_vcall_init(M_PTR(self, 0x30U), 0U);
        }
    }

    obj = heap_alloc((void *)0x1c);
    M_PTR(self, 0x58U) = obj;
    if (obj != (void *)0) {
        prime_disp_timing_cfg_new((PrimeDispTimingCfg *)obj);
        subobj_vcall_init(obj, 0U);
    }

    obj = heap_alloc((void *)0xc0);
    if (obj != (void *)0) {
        cls_1059d9d0_new((cls_1059d9d0 *)obj);
    }
    M_PTR(self, 0x70U) = obj;

    obj = heap_alloc((void *)0xf8);
    M_PTR(self, 0x6cU) = obj;
    if (obj != (void *)0) {
        uintptr_t ccm;
        capture_seq_ctrl_new((CaptureSequenceCtrl *)obj);
        ((cls_1059d1d8 *)obj)->field_0x24 = (uintptr_t)M_PTR(self, 0x14U);
        *(void **)((uint8_t *)M_PTR(self, 0x6cU) + 0x30) = M_PTR(self, 0x70U);
        *(void **)((uint8_t *)M_PTR(self, 0x6cU) + 0x28) = M_PTR(self, 0x30U);
        *(void **)((uint8_t *)M_PTR(self, 0x6cU) + 0x38) = M_PTR(self, 0x28U);
        *(void **)((uint8_t *)M_PTR(self, 0x6cU) + 0x3c) = M_PTR(self, 0x48U);
        ccm = (uintptr_t)cpucom_channel_mgr_get_instance();
        *(uint32_t *)((uint8_t *)M_PTR(self, 0x6cU) + 0x34) = *(uint32_t *)(ccm + 0x08);
        *(void **)((uint8_t *)M_PTR(self, 0x6cU) + 0x40) = M_PTR(self, 0x58U);
        subobj_vcall_init(M_PTR(self, 0x6cU), 0U);
    }

    obj = heap_alloc((void *)0x2c);
    M_PTR(self, 0x38U) = obj;
    if (obj != (void *)0) {
        prime_huff_sched_new((PrimeHuffCodecSched *)obj);
        *(void **)((uint8_t *)obj + 0x10) = M_PTR(self, 0x14U);
        subobj_vcall_init(M_PTR(self, 0x38U), 0U);
    }

    obj = heap_alloc((void *)0x50);
    M_PTR(self, 0x40U) = obj;
    if (obj != (void *)0) {
        prime_rescon_sched_new((PrimeResconSched *)obj);
        *(void **)((uint8_t *)obj + 0x1c) = M_PTR(self, 0x14U);
        subobj_vcall_init(M_PTR(self, 0x40U), 0U);
    }

    obj = heap_alloc((void *)0x04);
    M_PTR(self, 0x5cU) = obj;
    if (obj != (void *)0) {
        prime_grid_dma_helper_new((PrimeGridDmaHelper *)obj);
        subobj_vcall_init(obj, 0U);
    }

    obj = heap_alloc((void *)0x2c);
    M_PTR(self, 0x60U) = obj;
    if (obj != (void *)0) {
        prime_resize_dma_sched_new((PrimeResizeDmaSched *)obj);
        *(void **)((uint8_t *)obj + 0x10) = M_PTR(self, 0x14U);
        subobj_vcall_init(M_PTR(self, 0x60U), 0U);
    }

    obj = heap_alloc((void *)0x60);
    M_PTR(self, 0x78U) = obj;
    if (obj != (void *)0) {
        cls_105f9a64_new((int *)obj);
        subobj_vcall_init(obj, 0U);
    }

    obj = heap_alloc((void *)0x24);
    M_PTR(self, 0x7cU) = obj;
    if (obj != (void *)0) {
        img_proc_task_worker_new((ImgProcTaskWorker *)obj);
        *(void **)((uint8_t *)obj + 0x20) = M_PTR(self, 0x78U);
        subobj_vcall_init(M_PTR(self, 0x7cU), 0U);
    }

    obj = heap_alloc((void *)0x34);
    M_PTR(self, 0x04U) = obj;
    if (obj != (void *)0) {
        cls_1059df50_new((cls_1059df50 *)obj);
        ((cls_1059df50 *)obj)->field_0x24 = (uintptr_t)M_PTR(self, 0x08U);
        subobj_vcall_init(M_PTR(self, 0x04U), 0U);
    }

    obj = heap_alloc((void *)0x40);
    M_PTR(self, 0x0cU) = obj;
    if (obj != (void *)0) {
        ImgProcAuxSubsysMgr *aux;
        cls_105c39a4_new(obj);
        *(void **)((uint8_t *)obj + 0x24) = M_PTR(self, 0x10U);
        aux = img_proc_aux_subsys_mgr_get_instance();
        *(uint32_t *)((uint8_t *)M_PTR(self, 0x0cU) + 0x28) = *(uint32_t *)((uint8_t *)aux + 0x04);
        aux = img_proc_aux_subsys_mgr_get_instance();
        *(uint32_t *)((uint8_t *)M_PTR(self, 0x0cU) + 0x2c) = *(uint32_t *)((uint8_t *)aux + 0x08);
        *(void **)((uint8_t *)M_PTR(self, 0x0cU) + 0x30) = M_PTR(self, 0x5cU);
        subobj_vcall_init(M_PTR(self, 0x0cU), 0U);
    }

    obj = heap_alloc((void *)0x34);
    M_PTR(self, 0x3cU) = obj;
    if (obj != (void *)0) {
        prime_rescon_client_new((PrimeResconClient *)obj);
        *(void **)((uint8_t *)obj + 0x24) = M_PTR(self, 0x40U);
        *(void **)((uint8_t *)M_PTR(self, 0x3cU) + 0x28) = M_PTR(self, 0x1cU);
        subobj_vcall_init(M_PTR(self, 0x3cU), 0U);
    }

    obj = heap_alloc((void *)0x44);
    M_PTR(self, 0x20U) = obj;
    if (obj != (void *)0) {
        kp_cls_105d49dc_new(obj);
        *(void **)((uint8_t *)obj + 0x30) = M_PTR(self, 0x24U);
        subobj_vcall_init(M_PTR(self, 0x20U), 0U);
    }

    obj = heap_alloc((void *)0x330);
    M_PTR(self, 0x4cU) = obj;
    if (obj != (void *)0) {
        uintptr_t mrm;
        prime_media_write_client_new((PrimeMediaWriteClient *)obj);
        mrm = (uintptr_t)media_root_mgr_get_instance();
        *(uint32_t *)((uint8_t *)obj + 0x300) = *(uint32_t *)(mrm + 0x0c);
        mrm = (uintptr_t)media_root_mgr_get_instance();
        *(uint32_t *)((uint8_t *)M_PTR(self, 0x4cU) + 0x2fc) = *(uint32_t *)(mrm + 0x04);
        mrm = (uintptr_t)media_root_mgr_get_instance();
        *(uint32_t *)((uint8_t *)M_PTR(self, 0x4cU) + 0x304) = *(uint32_t *)(mrm + 0x08);
        subobj_vcall_init(M_PTR(self, 0x4cU), 0U);
    }

    obj = heap_alloc((void *)sizeof(ImgpClient));
    M_PTR(self, 0x18U) = obj;
    if (obj != (void *)0) {
        ImgpClient *client = imgp_client_new((ImgpClient *)obj);
        client->imgp_scheduler    = (uintptr_t)M_PTR(self, 0x1cU);
        ((ImgpClient *)M_PTR(self, 0x18U))->isp_packet_engine = (uintptr_t)M_PTR(self, 0x40U);
        subobj_vcall_init(M_PTR(self, 0x18U), 0U);
    }

    obj = heap_alloc((void *)0x34);
    M_PTR(self, 0x64U) = obj;
    if (obj != (void *)0) {
        aeev_cls_105d4108_new((uint32_t *)obj);
        *(void **)((uint8_t *)obj + 0x24) = M_PTR(self, 0x40U);
        *(void **)((uint8_t *)M_PTR(self, 0x64U) + 0x28) = M_PTR(self, 0x60U);
        subobj_vcall_init(M_PTR(self, 0x64U), 0U);
    }

    obj = heap_alloc((void *)0x30);
    M_PTR(self, 0x34U) = obj;
    if (obj != (void *)0) {
        prime_huff_client_new((PrimeHuffCodecClient *)obj);
        *(void **)((uint8_t *)obj + 0x24) = M_PTR(self, 0x38U);
        subobj_vcall_init(M_PTR(self, 0x34U), 0U);
    }

    obj = heap_alloc((void *)0x30);
    M_PTR(self, 0x44U) = obj;
    if (obj != (void *)0) {
        prime_imgpb_client_new((PrimeImgpBClient *)obj);
        *(void **)((uint8_t *)obj + 0x24) = M_PTR(self, 0x1cU);
        subobj_vcall_init(M_PTR(self, 0x44U), 0U);
    }

    obj = heap_alloc((void *)0x34);
    M_PTR(self, 0x50U) = obj;
    if (obj != (void *)0) {
        prime_jpeg_client_new((PrimeJpegCodecClient *)obj);
        *(void **)((uint8_t *)obj + 0x24) = M_PTR(self, 0x1cU);
        *(void **)((uint8_t *)M_PTR(self, 0x50U) + 0x28) = M_PTR(self, 0x40U);
        subobj_vcall_init(M_PTR(self, 0x50U), 0U);
    }

    obj = heap_alloc((void *)0x30);
    M_PTR(self, 0x54U) = obj;
    if (obj != (void *)0) {
        prime_raw_dev_client_new((PrimeRawDevClient *)obj);
        *(void **)((uint8_t *)obj + 0x24) = M_PTR(self, 0x40U);
        subobj_vcall_init(M_PTR(self, 0x54U), 0U);
    }

    obj = heap_alloc((void *)0x40);
    M_PTR(self, 0x68U) = obj;
    if (obj != (void *)0) {
        prime_buf_pool_client_new((PrimeBufPoolClient *)obj);
        *(void **)((uint8_t *)obj + 0x24) = M_PTR(self, 0x1cU);
        *(void **)((uint8_t *)M_PTR(self, 0x68U) + 0x28) = M_PTR(self, 0x40U);
        *(void **)((uint8_t *)M_PTR(self, 0x68U) + 0x2c) = M_PTR(self, 0x60U);
        *(void **)((uint8_t *)M_PTR(self, 0x68U) + 0x30) = M_PTR(self, 0x54U);
        *(void **)((uint8_t *)M_PTR(self, 0x68U) + 0x34) = M_PTR(self, 0x50U);
        subobj_vcall_init(M_PTR(self, 0x68U), 0U);
    }
}

/* @k10d reset_all_subobject_states @ 0x104fbaa8
 * name: verified (ImgProcSubsysMgr vslot[3]: start all 30 active sub-objects + ImgProcAuxSubsysMgr)
 * unit: hardware
 * @end */
uint32_t img_proc_subsys_mgr_start(ImgProcSubsysMgr *self, uint32_t mode_arg)
{
    uint32_t i;

    for (i = 0U; i < 4U; i++) {
        subobj_vcall_start(self->members[kStartPreAux[i]], 0U);
    }
    subobj_vcall_start((void *)img_proc_aux_subsys_mgr_get_instance(), mode_arg);
    for (i = 0U; i < 26U; i++) {
        subobj_vcall_start(self->members[kStartPostAux[i]], 0U);
    }
    return 1U;
}

/* @k10d release_twenty_one_members @ 0x104fbd66
 * name: verified (ImgProcSubsysMgr vslot[4]: stop and destroy all 30 active sub-objects + ImgProcAuxSubsysMgr)
 * unit: hardware
 * @end */
void img_proc_subsys_mgr_stop(ImgProcSubsysMgr *self)
{
    uint32_t i;

    for (i = 0U; i < 13U; i++) {
        uint8_t idx = kStopPreAux[i];
        if (self->members[idx] != (void *)0) {
            subobj_vcall_stop(self->members[idx]);
            if (self->members[idx] != (void *)0) {
                subobj_vcall_delete(self->members[idx], 3U);
            }
        }
        self->members[idx] = (void *)0;
    }
    subobj_vcall_stop((void *)img_proc_aux_subsys_mgr_get_instance());
    for (i = 0U; i < 17U; i++) {
        uint8_t idx = kStopPostAux[i];
        if (self->members[idx] != (void *)0) {
            subobj_vcall_stop(self->members[idx]);
            if (self->members[idx] != (void *)0) {
                subobj_vcall_delete(self->members[idx], 3U);
            }
        }
        self->members[idx] = (void *)0;
    }
}

/* @k10d release_subobject_references @ 0x104fc52a
 * name: verified (ImgProcSubsysMgr vslot[5]: launch ImgProcAuxSubsysMgr + 14 RTOS worker tasks)
 * unit: hardware
 * @end */
void img_proc_subsys_mgr_launch_tasks(ImgProcSubsysMgr *self)
{
    uint32_t i;

    subobj_vcall_launch((void *)img_proc_aux_subsys_mgr_get_instance());
    for (i = 0U; i < 14U; i++) {
        uint8_t *base = (uint8_t *)self->members[kLaunchTasks[i].member_idx];
        rtos_task_start((RtosTask *)(void *)(base + kLaunchTasks[i].task_off));
    }
}

/* @k10d cls_105d436c_new @ 0x104fc616
 * name: verified (ImgProcSubsysMgr constructor; 0x80 B, vtable 0x105d436c)
 * unit: hardware
 * @end */
ImgProcSubsysMgr *img_proc_subsys_mgr_new(ImgProcSubsysMgr *self)
{
    if ((self != (ImgProcSubsysMgr *)0) ||
        (self = (ImgProcSubsysMgr *)heap_alloc((void *)sizeof(ImgProcSubsysMgr)),
         self != (ImgProcSubsysMgr *)0)) {
        uint32_t i;
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105d436c/*ROM*/;
        for (i = 0U; i < 31U; i++) {
            self->members[i] = (void *)0;
        }
    }
    return self;
}

/* @k10d cls_105d436c_delete @ 0x104fc6c8
 * name: verified (ImgProcSubsysMgr deleting destructor)
 * unit: hardware
 * @end */
void img_proc_subsys_mgr_delete(ImgProcSubsysMgr *self, uint32_t flags)
{
    if (self != (ImgProcSubsysMgr *)0) {
        uint32_t i;
        self->vtable = (uint32_t)(void *)0x105d436c/*ROM*/;
        for (i = 0U; i < 31U; i++) {
            if (self->members[i] != (void *)0) {
                subobj_vcall_delete(self->members[i], 3U);
            }
        }
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
