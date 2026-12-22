#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_event_mgr.h"
#include "cpucom_diag_handlers.h"
#include "osd_blitter.h"
#include "cpucom_channel_mgr.h"
#include "cpucom_release_count.h"
#include "camera_model_info.h"
#include "event_ctx_subsys_mgr.h"
#include "cpucom_pkt_n.h"
#include "cpucom_status_at_pkt.h"
#include "io_ctrl_helpers.h"
#include "core_descriptor_ops.h"

/* @k10d set_flag_on_event_10008 @ 0x1042e246
 * name: verified (CpucomOsdDiagHandler StateListener callback: sets event_flag bit 0 on event 0x10008)
 * unit: hardware
 * @end */
uint32_t cpucom_osd_diag_on_event(CpucomOsdDiagHandler *self, int event_id, const int *arg)
{
    if ((event_id == 0x10008) && (*arg == 0)) {
        rtos_event_flag_set(&self->event_flag, 0x1U);
    }
    return 0U;
}

/* @k10d dispatch_mode_transition_request_1042e26c @ 0x1042e26c
 * name: verified (CpucomOsdDiagHandler dispatch: subcmd 0 configures OSD readout, subcmd 1 submits geom_req)
 * unit: hardware
 * @end */
uint32_t cpucom_osd_diag_dispatch(CpucomOsdDiagHandler *self, uint32_t slot, SettingsSnapshot *snap)
{
    uint8_t subcmd;
    bool mode_ok;
    int mode;
    uint32_t ret;
    uint32_t mode_arg;

    (void)slot;
    subcmd = snap->flags;
    settings_snap_set_header_b(snap, 0U);
    mode = cpucom_status_ctx_get_field(self->status_ctx, 1);
    mode_ok = (mode == 2) || (mode == 3);
    if (mode_ok) {
        if (subcmd == 0U) {
            settings_snap_set_header_b(snap, 0U);
            mode_arg = settings_snap_get_word(snap, 0);
            if (mode_arg < 0xeU) {
                osd_blitter_configure_readout(self->osd_blitter, (int)(mode_arg & 0xffffU), 0);
                ret = 0U;
            } else {
                ret = 0x83U;
            }
        } else if (subcmd == 1U) {
            const vtbl_entry *vt;
            settings_snap_set_header_b(snap, 0U);
            rtos_event_flag_clear(&self->event_flag, 1U);
            self->geom_req.w0 = 1U;
            self->geom_req.w4 = 3U;
            vt = *(const vtbl_entry *const *)self->req_target;
            vt[14].fn((int)(uintptr_t)self->req_target + (int)vt[14].adj,
                      (uintptr_t)&self->listener, 0, &self->geom_req);
            rtos_event_flag_wait_and(&self->event_flag, 1U, (uint32_t *)0, _DAT_105a2af0/*ROM*/);
            ret = 0U;
        } else {
            ret = 0x81U;
        }
    } else {
        ret = 0x84U;
    }
    return ret;
}

/* @k10d cls_1059ed0c_new @ 0x1042e352
 * name: verified (CpucomCamDiagHandler constructor: heap_alloc(0x14), vtable 0x1059ed0c)
 * unit: hardware
 * @end */
CpucomCamDiagHandler *cpucom_cam_diag_new(CpucomCamDiagHandler *self)
{
    if ((self != (CpucomCamDiagHandler *)0) ||
        (self = (CpucomCamDiagHandler *)heap_alloc((void *)sizeof(CpucomCamDiagHandler)),
         self != (CpucomCamDiagHandler *)0)) {
        cls_1059e87c_new((uint32_t *)(void *)self, 0xffU, 0x13U);
        self->base.field_0x0 = 0x1059ed0cU/*ROM*/;
        self->status_ch = (CpucomStatusChannel *)0;
        self->cam_ch = (CpucomCameraChannel *)0;
        self->status_ctx = (CpucomStatusCtx *)0;
    }
    return self;
}

/* @k10d cls_1059ed0c_delete @ 0x1042e398
 * name: verified (CpucomCamDiagHandler deleting destructor, vtable 0x1059ed0c)
 * unit: hardware
 * @end */
void cpucom_cam_diag_delete(CpucomCamDiagHandler *self, uint32_t flags)
{
    if (self != (CpucomCamDiagHandler *)0) {
        self->base.field_0x0 = 0x1059ed0cU/*ROM*/;
        cls_1059e87c_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d copy_three_fields_from_struct @ 0x1042e3ce
 * name: verified (CpucomCamDiagHandler init: caches status_ch, cam_ch, status_ctx from CpucomChannelMgr)
 * unit: hardware
 * @end */
uint32_t cpucom_cam_diag_init(CpucomCamDiagHandler *self, uint32_t unused_arg)
{
    CpucomChannelMgr *mgr;

    (void)unused_arg;
    mgr = (CpucomChannelMgr *)(uintptr_t)cpucom_channel_mgr_get_instance();
    self->status_ch = mgr->status_ch;
    self->cam_ch = mgr->cam_ch;
    self->status_ctx = mgr->status_ctx;
    return 1U;
}

/* @k10d return_1_stub_1042e3fc @ 0x1042e3fc
 * name: verified (CpucomCamDiagHandler start: returns 1)
 * unit: hardware
 * @end */
uint32_t cpucom_cam_diag_start(CpucomCamDiagHandler *self, uint32_t unused_arg)
{
    (void)self;
    (void)unused_arg;
    return 1U;
}

/* @k10d empty_stub_1042e400 @ 0x1042e400
 * name: verified (CpucomCamDiagHandler stop: bare ret returning r4 unchanged)
 * unit: hardware
 * @end */
uint32_t cpucom_cam_diag_stop(CpucomCamDiagHandler *self)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return (uint32_t)(uintptr_t)self;
}

/* @k10d dispatch_command_by_type_1042e402 @ 0x1042e402
 * name: verified (CpucomCamDiagHandler dispatch: subcmds 0..4 cam_ch 0x8a/8b/8c/8d/cb, subcmd 5 release count)
 * unit: hardware
 * @end */
uint32_t cpucom_cam_diag_dispatch(CpucomCamDiagHandler *self, uint32_t slot, SettingsSnapshot *snap)
{
    uint8_t subcmd;
    bool mode_ok;
    int rc;
    uint32_t arg0;
    uint32_t arg1;
    uint32_t ret;
    /* stock frame offsets 0x14..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
    struct {
        CpucomReleaseCount rel_cnt;
        uint8_t pad_0_[2];
        uint16_t out_val;
    } frame_;

    (void)slot;
    subcmd = snap->flags;
    settings_snap_set_header_b(snap, 0U);
    rc = cpucom_status_ctx_get_field(self->status_ctx, 1);
    mode_ok = (rc == 2) || (rc == 3);
    if (mode_ok) {
        switch (subcmd) {
        case 0U:
            settings_snap_set_header_b(snap, 0U);
            arg0 = settings_snap_get_word(snap, 0);
            arg1 = settings_snap_get_word(snap, 1);
            rc = cpucom_cam_cmd_0x8a(self->cam_ch, (char)arg0, (char)arg1);
            ret = (rc == 0) ? 0x82U : 0U;
            break;
        case 1U:
            settings_snap_set_header_b(snap, 0U);
            arg0 = settings_snap_get_word(snap, 0);
            rc = cpucom_cam_cmd_0x8b(self->cam_ch, arg0 & 0xffU);
            ret = (rc == 0) ? 0x82U : 0U;
            break;
        case 2U:
            settings_snap_set_header_b(snap, 0U);
            arg0 = settings_snap_get_word(snap, 0);
            rc = cpucom_cam_cmd_0x8c(self->cam_ch, arg0 & 0xffU);
            ret = (rc == 0) ? 0x82U : 0U;
            break;
        case 3U:
            settings_snap_set_header_b(snap, 0U);
            rc = (int)settings_snap_get_word(snap, 0);
            rc = cpucom_cam_cmd_0x8d(self->cam_ch, (uint)(rc != 0));
            ret = (rc == 0) ? 0x82U : 0U;
            break;
        case 4U:
            settings_snap_set_header_b(snap, 1U);
            frame_.out_val = 0U;
            rc = (int)settings_snap_get_word(snap, 0);
            rc = cpucom_cam_cmd_0xcb(self->cam_ch, (int)(rc != 0), &frame_.out_val);
            ret = (rc == 0) ? 0x82U : 0U;
            settings_snap_set_word(snap, (uint32_t)frame_.out_val, 0);
            break;
        case 5U:
            settings_snap_set_header_b(snap, 1U);
            cpucom_release_count_new(&frame_.rel_cnt);
            cpucom_status_get_pkt_r(self->status_ch, &frame_.rel_cnt);
            arg0 = cpucom_release_count_get_value(&frame_.rel_cnt);
            settings_snap_set_word(snap, arg0, 0);
            cpucom_release_count_delete(&frame_.rel_cnt, 2U);
            ret = 0U;
            break;
        default:
            ret = 0x81U;
            break;
        }
    } else {
        ret = 0x84U;
    }
    return ret;
}

/* @k10d cls_1059ed94_new @ 0x1042e612
 * name: verified (CpucomDelegateDiagHandler constructor: heap_alloc(0x10), vtable 0x1059ed94)
 * unit: hardware
 * @end */
CpucomDelegateDiagHandler *cpucom_delegate_diag_new(CpucomDelegateDiagHandler *self)
{
    if ((self != (CpucomDelegateDiagHandler *)0) ||
        (self = (CpucomDelegateDiagHandler *)heap_alloc((void *)sizeof(CpucomDelegateDiagHandler)),
         self != (CpucomDelegateDiagHandler *)0)) {
        cls_1059e87c_new((uint32_t *)(void *)self, 4U, 5U);
        self->base.field_0x0 = 0x1059ed94U/*ROM*/;
        self->delegate = (void *)0;
        self->status_ctx = (CpucomStatusCtx *)0;
    }
    return self;
}

/* @k10d cls_1059ed94_delete @ 0x1042e654
 * name: verified (CpucomDelegateDiagHandler deleting destructor, vtable 0x1059ed94)
 * unit: hardware
 * @end */
void cpucom_delegate_diag_delete(CpucomDelegateDiagHandler *self, uint32_t flags)
{
    if (self != (CpucomDelegateDiagHandler *)0) {
        self->base.field_0x0 = 0x1059ed94U/*ROM*/;
        cls_1059e87c_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d copy_word_from_global_1042e68a @ 0x1042e68a
 * name: verified (CpucomDelegateDiagHandler init: caches status_ctx from CpucomChannelMgr)
 * unit: hardware
 * @end */
uint32_t cpucom_delegate_diag_init(CpucomDelegateDiagHandler *self, uint32_t unused_arg)
{
    CpucomChannelMgr *mgr;

    (void)unused_arg;
    mgr = (CpucomChannelMgr *)(uintptr_t)cpucom_channel_mgr_get_instance();
    self->status_ctx = mgr->status_ctx;
    return 1U;
}

/* @k10d return_1_stub_1042e6a8 @ 0x1042e6a8
 * name: verified (CpucomDelegateDiagHandler start: returns 1)
 * unit: hardware
 * @end */
uint32_t cpucom_delegate_diag_start(CpucomDelegateDiagHandler *self, uint32_t unused_arg)
{
    (void)self;
    (void)unused_arg;
    return 1U;
}

/* @k10d empty_stub_1042e6ac @ 0x1042e6ac
 * name: verified (CpucomDelegateDiagHandler stop: bare ret returning r4 unchanged)
 * unit: hardware
 * @end */
uint32_t cpucom_delegate_diag_stop(CpucomDelegateDiagHandler *self)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return (uint32_t)(uintptr_t)self;
}

/* @k10d check_mode_and_dispatch_1042e6ae @ 0x1042e6ae
 * name: verified (CpucomDelegateDiagHandler dispatch slot A: checks mode 2|3, delegates to vslot[3])
 * unit: hardware
 * @end */
uint32_t cpucom_delegate_diag_dispatch_a(CpucomDelegateDiagHandler *self, uint32_t slot, uint32_t arg)
{
    int mode;

    mode = cpucom_status_ctx_get_field(self->status_ctx, 1);
    if ((mode == 2) || (mode == 3)) {
        return cpucom_delegate_diag_invoke(self, slot, arg);
    }
    return 0x84U;
}

/* @k10d check_state_and_dispatch_1042e6ea @ 0x1042e6ea
 * name: verified (CpucomDelegateDiagHandler dispatch slot B: checks mode 2|3, delegates to vslot[3])
 * unit: hardware
 * @end */
uint32_t cpucom_delegate_diag_dispatch_b(CpucomDelegateDiagHandler *self, uint32_t slot, uint32_t arg)
{
    int mode;

    mode = cpucom_status_ctx_get_field(self->status_ctx, 1);
    if ((mode == 2) || (mode == 3)) {
        return cpucom_delegate_diag_invoke(self, slot, arg);
    }
    return 0x84U;
}

/* @k10d invoke_virtual_slot_3_1042e726 @ 0x1042e726
 * name: verified (CpucomDelegateDiagHandler helper: invokes delegate vslot[3] or returns 0x81 if NULL)
 * unit: hardware
 * @end */
uint32_t cpucom_delegate_diag_invoke(CpucomDelegateDiagHandler *self, uint32_t arg1, uint32_t arg2)
{
    const vtbl_entry *vt;

    if (self->delegate == (void *)0) {
        return 0x81U;
    }
    vt = *(const vtbl_entry *const *)self->delegate;
    return vt[3].fn((int)vt[3].adj + (int)(uintptr_t)self->delegate, arg1, arg2);
}

/* @k10d cls_1059eec4_new @ 0x1042e74c
 * name: verified (CpucomSysInfoDiagHandler constructor: heap_alloc(0x7c), vtable 0x1059eec4)
 * unit: hardware
 * @end */
CpucomSysInfoDiagHandler *cpucom_sysinfo_diag_new(CpucomSysInfoDiagHandler *self)
{
    if ((self != (CpucomSysInfoDiagHandler *)0) ||
        (self = (CpucomSysInfoDiagHandler *)heap_alloc((void *)sizeof(CpucomSysInfoDiagHandler)),
         self != (CpucomSysInfoDiagHandler *)0)) {
        cls_1059e87c_new((uint32_t *)(void *)self, 0U, 1U);
        self->base.field_0x0 = 0x1059eec4U/*ROM*/;
        init_64_byte_struct(self->word_block);
        camera_model_info_new((int)(uintptr_t)&self->model_info);
        self->exposure_ctx = (void *)0;
        self->obj_50 = (void *)0;
        self->obj_54 = (void *)0;
        self->mode_snap_ctx = (void *)0;
        self->obj_5c = (void *)0;
        self->status_ch = (CpucomStatusChannel *)0;
        self->ctrl_ch = (CpucomCtrlChannel *)0;
        self->status_ctx = (CpucomStatusCtx *)0;
        self->batt_ch = (CpucomBattChannel *)0;
        self->fwinfo_ch = (CpucomFwInfoChannel *)0;
        rtos_event_flag_new(&self->event_flag);
    }
    return self;
}

/* @k10d cls_1059eec4_delete @ 0x1042e7d2
 * name: verified (CpucomSysInfoDiagHandler deleting destructor, vtable 0x1059eec4)
 * unit: hardware
 * @end */
void cpucom_sysinfo_diag_delete(CpucomSysInfoDiagHandler *self, uint32_t flags)
{
    if (self != (CpucomSysInfoDiagHandler *)0) {
        self->base.field_0x0 = 0x1059eec4U/*ROM*/;
        rtos_event_flag_delete(&self->event_flag, 2U);
        camera_model_info_delete(&self->model_info, 2U);
        free_heap_if_flagged_1042f144(self->word_block, 2U);
        cls_1059e87c_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d copy_state_from_source @ 0x1042e832
 * name: verified (CpucomSysInfoDiagHandler init: caches 5 CPUCOM channels and creates auto event_flag)
 * unit: hardware
 * @end */
uint32_t cpucom_sysinfo_diag_init(CpucomSysInfoDiagHandler *self, uint32_t unused_arg)
{
    CpucomChannelMgr *mgr;

    (void)unused_arg;
    mgr = (CpucomChannelMgr *)(uintptr_t)cpucom_channel_mgr_get_instance();
    self->status_ch = mgr->status_ch;
    self->ctrl_ch = mgr->ctrl_ch;
    self->status_ctx = mgr->status_ctx;
    self->batt_ch = mgr->batt_ch;
    self->fwinfo_ch = mgr->fwinfo_ch;
    rtos_event_flag_create_auto(&self->event_flag, 0U);
    return 1U;
}

/* @k10d return_1_stub_1042e87e @ 0x1042e87e
 * name: verified (CpucomSysInfoDiagHandler start: returns 1)
 * unit: hardware
 * @end */
uint32_t cpucom_sysinfo_diag_start(CpucomSysInfoDiagHandler *self, uint32_t unused_arg)
{
    (void)self;
    (void)unused_arg;
    return 1U;
}

/* @k10d empty_stub_1042e882 @ 0x1042e882
 * name: verified (CpucomSysInfoDiagHandler stop: bare ret returning r4 unchanged)
 * unit: hardware
 * @end */
uint32_t cpucom_sysinfo_diag_stop(CpucomSysInfoDiagHandler *self)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return (uint32_t)(uintptr_t)self;
}

/* @k10d dispatch_mode_transition_request_1042e884 @ 0x1042e884
 * name: verified (CpucomSysInfoDiagHandler dispatch: subcmds 0..9 system/mode/model/status info)
 * unit: hardware
 * @end */
uint32_t cpucom_sysinfo_diag_dispatch(CpucomSysInfoDiagHandler *self, uint32_t slot, SettingsSnapshot *snap)
{
    uint8_t subcmd;
    bool mode_ok;
    int iVar3;
    uint32_t uVar4;
    uint16_t uVar10;
    uint32_t uVar5;
    uint32_t *puVar6;
    int iVar7;
    int iVar8;
    int iVar9;
    uint32_t uVar11;
    /* stock frame offsets 0x1c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
    struct {
        CpucomPktN pkt_n;
        CpucomStatusAtPkt at_pkt;
    } frame_;

    (void)slot;
    subcmd = snap->flags;
    settings_snap_set_header_b(snap, 0U);
    iVar3 = cpucom_status_ctx_get_field(self->status_ctx, 1);
    mode_ok = (iVar3 == 2) || (iVar3 == 3);
    if ((!mode_ok) && (subcmd != 0U) && (subcmd != 1U)) {
        return 0x84U;
    }
    switch (subcmd) {
    case 0U:
        settings_snap_set_header_b(snap, 0U);
        iVar3 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
        iVar7 = *(int *)(uintptr_t)(iVar3 + 4);
        iVar3 = (int)settings_snap_get_word(snap, 0);
        rtos_event_flag_clear(&self->event_flag, 1U);
        iVar3 = mode_ctrl_execute_action(iVar7, (int)(uintptr_t)&self->event_flag, 1, (uint8_t)(iVar3 != 0));
        if (iVar3 == 0) {
            return 0x82U;
        }
        rtos_event_flag_wait_and(&self->event_flag, 1U, (uint32_t *)0, _DAT_105a2af0/*ROM*/);
        return 0U;
    case 1U:
        settings_snap_set_header_b(snap, 4U);
        puVar6 = settings_snap_data_ptr(snap);
        build_status_word_from_flags((int)(uintptr_t)self, puVar6);
        break;
    case 2U:
        settings_snap_set_header_b(snap, 0U);
        iVar3 = (int)(uintptr_t)settings_snap_data_ptr(snap);
        copy_twelve_words((int)(uintptr_t)self->word_block, iVar3);
        break;
    case 3U:
        settings_snap_set_header_b(snap, 0x10U);
        iVar3 = (int)settings_snap_get_word(snap, 0);
        if (iVar3 == 1) {
            invert_twelve_words_in_place((int)(uintptr_t)self->word_block);
        } else if (iVar3 == 2) {
            uVar4 = settings_snap_get_word(snap, 1);
            mask_fourteen_words_with_mask((int)(uintptr_t)self->word_block, uVar4);
        } else if (iVar3 == 3) {
            uVar4 = settings_snap_get_word(snap, 1);
            set_bits_in_four_structs((int)(uintptr_t)self->word_block, uVar4);
        } else if (iVar3 == 4) {
            iVar3 = (int)settings_snap_get_word(snap, 1);
            add_scalar_to_four_ints((int)(uintptr_t)self->word_block, iVar3);
        } else if (iVar3 == 5) {
            iVar3 = (int)settings_snap_get_word(snap, 1);
            subtract_scalar_from_four_ints((int)(uintptr_t)self->word_block, iVar3);
        }
        iVar3 = (int)(uintptr_t)settings_snap_data_ptr(snap);
        copy_48_bytes((int)(uintptr_t)self->word_block, iVar3);
        break;
    case 4U:
        settings_snap_set_header_b(snap, 2U);
        uVar11 = camera_model_info_get_hw_rev((uint32_t)(uintptr_t)&self->model_info);
        settings_snap_set_word(snap, uVar11, 0);
        uVar4 = camera_model_info_get_rom_field_20((uint32_t)(uintptr_t)&self->model_info);
        uVar5 = camera_model_info_get_model_id((uint32_t)(uintptr_t)&self->model_info);
        uVar5 = uVar5 & 0xffffU;
        iVar3 = 1;
        goto LAB_1042ead0;
    case 5U:
        return 0x81U;
    case 6U:
        settings_snap_set_header_b(snap, 1U);
        uVar10 = camera_model_info_get_fw_major();
        uVar5 = camera_model_info_get_fw_minor((uint32_t)(uintptr_t)&self->model_info);
        iVar3 = 0;
        uVar4 = (uint32_t)uVar10;
LAB_1042ead0:
        settings_snap_set_word(snap, (uVar4 << 0x10) | uVar5, iVar3);
        break;
    case 7U:
        settings_snap_set_header_b(snap, 1U);
        cpucom_pkt_n_new(&frame_.pkt_n);
        cpucom_status_get_pkt_n(self->status_ch, &frame_.pkt_n);
        uVar11 = cpucom_pkt_n_get_u32_0(&frame_.pkt_n);
        settings_snap_set_word(snap, uVar11, 0);
        cpucom_pkt_n_delete(&frame_.pkt_n, 2U);
        return 0U;
    case 8U:
        puVar6 = settings_snap_data_ptr(snap);
        iVar3 = serialize_object_fields_to_buffer((int)(uintptr_t)self, puVar6);
        settings_snap_set_header_b(snap, (uint32_t)iVar3);
        break;
    case 9U:
        iVar3 = cpucom_status_ctx_get_field(self->status_ctx, 2);
        iVar7 = cpucom_status_ctx_get_field(self->status_ctx, 0xd);
        iVar8 = cpucom_status_ctx_get_field(self->status_ctx, 0x15);
        cpucom_status_ctx_get_field(self->status_ctx, 0xb);
        cpucom_status_at_pkt_new(&frame_.at_pkt);
        cpucom_status_get_pkt_at(self->status_ch, &frame_.at_pkt);
        iVar9 = cpucom_status_at_pkt_get_field(&frame_.at_pkt, 0);
        if ((iVar9 == 7) || (iVar9 == 8) || (iVar9 == 9) || (iVar9 == 10) || (iVar9 == 0xb) ||
            (iVar9 == 0xc) || (iVar3 == 1) || (iVar7 == 1) || (iVar8 == 1)) {
            uVar11 = 0x82U;
        } else {
            settings_snap_set_header_b(snap, 0U);
            iVar3 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
            iVar7 = *(int *)(uintptr_t)(iVar3 + 4);
            iVar3 = (int)settings_snap_get_word(snap, 0);
            if (iVar3 == 1) {
                iVar3 = 4;
            } else if (iVar3 == 2) {
                iVar3 = 2;
            } else if (iVar3 == 3) {
                iVar3 = 1;
            } else {
                if (iVar3 != 4) {
                    uVar11 = 0x83U;
                    goto LAB_1042eca0;
                }
                iVar3 = 0;
            }
            rtos_event_flag_clear(&self->event_flag, 2U);
            iVar3 = dispatch_mode_transition_10430fa2(iVar7, (int)(uintptr_t)&self->event_flag, 2, iVar3);
            if (iVar3 == 0) {
                uVar11 = 0x82U;
            } else {
                rtos_event_flag_wait_and(&self->event_flag, 2U, (uint32_t *)0, _DAT_105a2af0/*ROM*/);
                uVar11 = 0U;
            }
        }
LAB_1042eca0:
        cpucom_status_at_pkt_delete(&frame_.at_pkt, 2U);
        return uVar11;
    default:
        return 0x81U;
    }
    return 0U;
}
