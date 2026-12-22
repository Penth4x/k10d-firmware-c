/* Target #110 Phase B: ImgpClient (cls_105d47d4, 0x34 bytes, 17 methods).
 * 0x104fcc6a..0x104fe10d — Milbeaut M-4 2D IMGP client task & multi-pass
 * pipeline submitter.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_mgr_277.h"
#include "imgp_engine_scheduler.h"
#include "prime_pipeline_clients.h"
#include "imgp_client.h"

/* @k10d imgp_client_new @ 0x104fcc6a
 * name: verified (ImgpClient ctor: heap_alloc(0x34) when NULL; vtables 0x105d47d4/0x105d480c/0x105d4824)
 * unit: hardware
 * @end */
ImgpClient *imgp_client_new(ImgpClient *self)
{
    if ((self != (ImgpClient *)0) ||
        (self = (ImgpClient *)heap_alloc((void *)sizeof(ImgpClient)),
         self != (ImgpClient *)0)) {
        subsystem_base_new(&self->base);
        state_listener_base_new(&self->listener);
        rtos_msg_task_new(&self->msg_task);
        self->base.vtable          = 0x105d47d4U/*ROM*/;
        self->listener.vtable      = 0x105d480cU/*ROM*/;
        self->msg_task.task.vtable = 0x105d4824U/*ROM*/;
        self->imgp_scheduler       = 0U;
        self->isp_packet_engine    = 0U;
        rtos_event_flag_new(&self->done_flag);
    }
    return self;
}

/* @k10d imgp_client_delete @ 0x104fcce0
 * name: verified (ImgpClient deleting dtor: resets vtables, destroys members/bases, heap_free under flags&1)
 * unit: hardware
 * @end */
void imgp_client_delete(ImgpClient *self, uint32_t flags)
{
    if (self != (ImgpClient *)0) {
        self->base.vtable          = 0x105d47d4U/*ROM*/;
        self->listener.vtable      = 0x105d480cU/*ROM*/;
        self->msg_task.task.vtable = 0x105d4824U/*ROM*/;
        rtos_event_flag_delete(&self->done_flag, 2U);
        rtos_msg_task_delete(&self->msg_task, 0U);
        state_listener_base_delete(&self->listener, 0U);
        subsystem_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d imgp_client_init @ 0x104fcd54
 * name: verified (ImgpClient vslot[2]: create done_flag & start message task prio=0xf stack=0x1000 pool=4)
 * unit: hardware
 * @end */
uint32_t imgp_client_init(ImgpClient *self)
{
    rtos_event_flag_create_auto(&self->done_flag, 0U);
    rtos_task_alloc_and_create(&self->msg_task.task, 0xf, 0x1000, 4);
    return 1U;
}

/* @k10d imgp_client_start @ 0x104fcd84
 * name: verified (ImgpClient vslot[3]: reset camera state flag 0x11 -> 0, return 1)
 * unit: hardware
 * @end */
uint32_t imgp_client_start(void)
{
    void *state_mgr = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(state_mgr, 0x11, 0);
    return 1U;
}

/* @k10d imgp_client_vslot4_noop @ 0x104fcda0
 * name: verified (ImgpClient vslot[4] bare-ret no-op)
 * unit: hardware
 * @end */
uint32_t imgp_client_vslot4_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d imgp_client_on_done @ 0x104fcda2
 * name: verified (wake waiting task via done_flag bit 1 on completion events 0x400001 / 0x400003 / 0x300002)
 * unit: hardware
 * @end */
uint32_t imgp_client_on_done(ImgpClient *self, int32_t event_id)
{
    if (((event_id == 0x400001) || (event_id == 0x400003)) || (event_id == 0x300002)) {
        rtos_event_flag_set(&self->done_flag, 0x1U);
    }
    return 0U;
}

/* @k10d imgp_client_dispatch_event @ 0x104fcde8
 * name: verified (ImgpClient message-task handler: dispatch 0xa00001..0xa0000a jobs & notify reply listener)
 * unit: hardware
 * @end */
void imgp_client_dispatch_event(ImgpClient *self, int32_t *msg)
{
    void *state_mgr;
    int32_t vtbl;

    if (msg != (int32_t *)0) {
        if (msg[2] == 0xa0000a) {
            state_mgr = (void *)get_or_init_singleton_object_1051d40e();
            update_camera_state_flags(state_mgr, 0x11, 4);
            imgp_client_submit_optional_pair(self, (uint32_t *)(uintptr_t)msg[1]);
            vtbl = *(int32_t *)(uintptr_t)msg[0];
            (((vtbl_entry *)(uintptr_t)vtbl)[2].fn)(
                (char *)(uintptr_t)msg[0] + (int)((vtbl_entry *)(uintptr_t)vtbl)[2].adj,
                0xa0000a, msg[3]);
        } else if (msg[2] == 0xa00001) {
            state_mgr = (void *)get_or_init_singleton_object_1051d40e();
            update_camera_state_flags(state_mgr, 0x11, 1);
            imgp_client_submit_c_job(self, (uint32_t *)(uintptr_t)msg[1]);
            vtbl = *(int32_t *)(uintptr_t)msg[0];
            (((vtbl_entry *)(uintptr_t)vtbl)[2].fn)(
                (char *)(uintptr_t)msg[0] + (int)((vtbl_entry *)(uintptr_t)vtbl)[2].adj,
                0xa00001, msg[3]);
        } else if (msg[2] == 0xa00002) {
            state_mgr = (void *)get_or_init_singleton_object_1051d40e();
            update_camera_state_flags(state_mgr, 0x11, 2);
            imgp_client_submit_a_job(self, (int32_t *)(uintptr_t)msg[1]);
            vtbl = *(int32_t *)(uintptr_t)msg[0];
            (((vtbl_entry *)(uintptr_t)vtbl)[2].fn)(
                (char *)(uintptr_t)msg[0] + (int)((vtbl_entry *)(uintptr_t)vtbl)[2].adj,
                0xa00002, msg[3]);
        } else if (msg[2] == 0xa00003) {
            state_mgr = (void *)get_or_init_singleton_object_1051d40e();
            update_camera_state_flags(state_mgr, 0x11, 3);
            imgp_client_submit_b_job(self, (uint32_t *)(uintptr_t)msg[1]);
            vtbl = *(int32_t *)(uintptr_t)msg[0];
            (((vtbl_entry *)(uintptr_t)vtbl)[2].fn)(
                (char *)(uintptr_t)msg[0] + (int)((vtbl_entry *)(uintptr_t)vtbl)[2].adj,
                0xa00003, msg[3]);
        } else if (msg[2] == 0xa00005) {
            state_mgr = (void *)get_or_init_singleton_object_1051d40e();
            update_camera_state_flags(state_mgr, 0x11, 4);
            imgp_client_submit_c_split_job(self, (uint32_t *)(uintptr_t)msg[1]);
            vtbl = *(int32_t *)(uintptr_t)msg[0];
            (((vtbl_entry *)(uintptr_t)vtbl)[2].fn)(
                (char *)(uintptr_t)msg[0] + (int)((vtbl_entry *)(uintptr_t)vtbl)[2].adj,
                0xa00005, msg[3]);
        } else if (msg[2] == 0xa00006) {
            state_mgr = (void *)get_or_init_singleton_object_1051d40e();
            update_camera_state_flags(state_mgr, 0x11, 5);
            imgp_client_submit_isp_packet_job(self, (uint32_t *)(uintptr_t)msg[1]);
            vtbl = *(int32_t *)(uintptr_t)msg[0];
            (((vtbl_entry *)(uintptr_t)vtbl)[2].fn)(
                (char *)(uintptr_t)msg[0] + (int)((vtbl_entry *)(uintptr_t)vtbl)[2].adj,
                0xa00006, msg[3]);
        } else if (msg[2] == 0xa00004) {
            state_mgr = (void *)get_or_init_singleton_object_1051d40e();
            update_camera_state_flags(state_mgr, 0x11, 6);
            imgp_client_submit_three_b_jobs(self, (int32_t *)(uintptr_t)msg[1]);
            vtbl = *(int32_t *)(uintptr_t)msg[0];
            (((vtbl_entry *)(uintptr_t)vtbl)[2].fn)(
                (char *)(uintptr_t)msg[0] + (int)((vtbl_entry *)(uintptr_t)vtbl)[2].adj,
                0xa00004, msg[3]);
        } else if (msg[2] == 0xa00007) {
            state_mgr = (void *)get_or_init_singleton_object_1051d40e();
            update_camera_state_flags(state_mgr, 0x11, 7);
            imgp_client_submit_a_status_job(self, (uint32_t *)(uintptr_t)msg[1]);
            vtbl = *(int32_t *)(uintptr_t)msg[0];
            (((vtbl_entry *)(uintptr_t)vtbl)[2].fn)(
                (char *)(uintptr_t)msg[0] + (int)((vtbl_entry *)(uintptr_t)vtbl)[2].adj,
                0xa00007, msg[3]);
        } else if (msg[2] == 0xa00008) {
            state_mgr = (void *)get_or_init_singleton_object_1051d40e();
            update_camera_state_flags(state_mgr, 0x11, 4);
            imgp_client_run_two_pass_c_job(self, (uintptr_t)msg[1]);
            vtbl = *(int32_t *)(uintptr_t)msg[0];
            (((vtbl_entry *)(uintptr_t)vtbl)[2].fn)(
                (char *)(uintptr_t)msg[0] + (int)((vtbl_entry *)(uintptr_t)vtbl)[2].adj,
                0xa00008, msg[3]);
        } else if (msg[2] == 0xa00009) {
            vtbl = *(int32_t *)(uintptr_t)msg[0];
            (((vtbl_entry *)(uintptr_t)vtbl)[2].fn)(
                (char *)(uintptr_t)msg[0] + (int)((vtbl_entry *)(uintptr_t)vtbl)[2].adj,
                0xa00009, msg[3]);
        }
        state_mgr = (void *)get_or_init_singleton_object_1051d40e();
        update_camera_state_flags(state_mgr, 0x11, 0);
    }
}

/* @k10d imgp_client_submit_three_b_jobs @ 0x104fd118
 * name: verified (submit 3-plane Y/Cb/Cr IMGP-B fill jobs with 4:2:2 / 4:2:0 subsampling)
 * unit: hardware
 * @end */
void imgp_client_submit_three_b_jobs(ImgpClient *self, int32_t *req)
{
    struct {
        int32_t  iStack_1c;
        uint16_t uStack_18;
        uint16_t uStack_16;
        uint16_t uStack_14;
        uint16_t uStack_12;
        uint16_t uStack_10;
        uint16_t uStack_e;
        uint32_t uStack_c;
    } _cfg_1c;
    int32_t *plane_desc = (int32_t *)(uintptr_t)req[0];

    _cfg_1c.iStack_1c = plane_desc[1];
    _cfg_1c.uStack_18 = *(uint16_t *)(plane_desc + 4);
    _cfg_1c.uStack_16 = *(uint16_t *)((uintptr_t)plane_desc + 0x12);
    _cfg_1c.uStack_14 = *(uint16_t *)(plane_desc + 5);
    _cfg_1c.uStack_12 = *(uint16_t *)((uintptr_t)plane_desc + 0x16);
    _cfg_1c.uStack_10 = *(uint16_t *)(plane_desc + 6);
    _cfg_1c.uStack_e  = *(uint16_t *)(req + 1);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_a_fill_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (void *)&self->listener,
                                      (uint32_t *)&_cfg_1c.iStack_1c);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_1c.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));

    _cfg_1c.iStack_1c = plane_desc[2];
    _cfg_1c.uStack_18 = (uint16_t)((int)(uint)*(ushort *)(plane_desc + 4) >> 1);
    if (*plane_desc == 1) {
        _cfg_1c.uStack_16 = *(uint16_t *)((uintptr_t)plane_desc + 0x12);
    } else {
        _cfg_1c.uStack_16 = (uint16_t)((int)(uint)*(ushort *)((uintptr_t)plane_desc + 0x12) >> 1);
    }
    _cfg_1c.uStack_14 = (uint16_t)((int)(uint)*(ushort *)(plane_desc + 5) >> 1);
    _cfg_1c.uStack_12 = (uint16_t)((int)(uint)*(ushort *)((uintptr_t)plane_desc + 0x16) >> 1);
    if (*plane_desc == 1) {
        _cfg_1c.uStack_10 = *(uint16_t *)(plane_desc + 6);
    } else {
        _cfg_1c.uStack_10 = (uint16_t)((int)(uint)*(ushort *)(plane_desc + 6) >> 1);
    }
    _cfg_1c.uStack_e = *(uint16_t *)((uintptr_t)req + 6);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_a_fill_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (void *)&self->listener,
                                      (uint32_t *)&_cfg_1c.iStack_1c);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_1c.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));

    _cfg_1c.iStack_1c = plane_desc[3];
    _cfg_1c.uStack_e  = *(uint16_t *)(req + 2);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_a_fill_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (void *)&self->listener,
                                      (uint32_t *)&_cfg_1c.iStack_1c);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_1c.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));
}

/* @k10d imgp_client_submit_a_job @ 0x104fd2c8
 * name: verified (submit synchronous IMGP-A job & copy histogram/status block for modes 2/3)
 * unit: hardware
 * @end */
void imgp_client_submit_a_job(ImgpClient *self, int32_t *req)
{
    struct {
        uint32_t uStack_38;
        int32_t  iStack_34;
        int32_t  iStack_30;
        uint16_t uStack_2c;
        uint16_t uStack_2a;
        uint16_t uStack_28;
        uint16_t uStack_26;
        uint16_t uStack_24;
        uint16_t uStack_22;
        uint16_t uStack_20;
        uint16_t uStack_1e;
        uint16_t uStack_1c;
        uint16_t uStack_1a;
        uint16_t uStack_18;
        int32_t  iStack_14;
        int32_t  iStack_10;
        uint32_t uStack_c;
    } _cfg_38;
    int32_t iVar1;
    uint32_t uVar2;
    uint32_t *puVar3;
    uint32_t *puVar4;

    _cfg_38.uStack_38 = 6U;
    switch (*req) {
    case 0:
        _cfg_38.uStack_38 = 0U;
        break;
    case 1:
        _cfg_38.uStack_38 = 1U;
        break;
    case 2:
        _cfg_38.uStack_38 = 2U;
        break;
    case 3:
        _cfg_38.uStack_38 = 3U;
        break;
    case 4:
        _cfg_38.uStack_38 = 4U;
        break;
    case 5:
        _cfg_38.uStack_38 = 5U;
        break;
    case 6:
        _cfg_38.uStack_38 = 6U;
        break;
    case 7:
        _cfg_38.uStack_38 = 7U;
        break;
    }
    _cfg_38.iStack_34 = req[1];
    _cfg_38.iStack_30 = req[2];
    _cfg_38.uStack_2c = *(uint16_t *)(req + 3);
    _cfg_38.uStack_2a = *(uint16_t *)((uintptr_t)req + 0xe);
    _cfg_38.uStack_28 = *(uint16_t *)(req + 4);
    _cfg_38.uStack_26 = *(uint16_t *)((uintptr_t)req + 0x12);
    _cfg_38.uStack_24 = *(uint16_t *)(req + 5);
    _cfg_38.uStack_22 = *(uint16_t *)((uintptr_t)req + 0x16);
    _cfg_38.uStack_20 = *(uint16_t *)(req + 6);
    _cfg_38.uStack_1e = *(uint16_t *)((uintptr_t)req + 0x1a);
    _cfg_38.uStack_1c = *(uint16_t *)(req + 7);
    _cfg_38.uStack_1a = *(uint16_t *)((uintptr_t)req + 0x1e);
    _cfg_38.uStack_18 = *(uint16_t *)(req + 8);
    _cfg_38.iStack_14 = req[9];
    _cfg_38.iStack_10 = req[10];
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_a_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (char *)&self->listener,
                                      &_cfg_38.uStack_38);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_38.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    if ((*req == 2) || (*req == 3)) {
        uVar2 = imgp_sched_a_get_opt((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler));
        *(short *)(req + 0xc) = (short)uVar2;
        puVar4 = (uint32_t *)(uintptr_t)req[0xb];
        if (puVar4 != (uint32_t *)0) {
            puVar3 = (uint32_t *)(uintptr_t)imgp_sched_a_get_lut_base((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler));
            iVar1 = 0x3f;
            do {
                *puVar4   = *puVar3;
                puVar4[1] = puVar3[1];
                puVar4[2] = puVar3[2];
                puVar4[3] = puVar3[3];
                puVar4    = puVar4 + 4;
                iVar1     = iVar1 - 1;
                puVar3    = puVar3 + 4;
            } while (-1 < iVar1);
        }
    }
    imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));
}

/* @k10d imgp_client_submit_c_job @ 0x104fd45a
 * name: verified (submit synchronous IMGP-C job via imgp_c_program_and_start_104fe5ce)
 * unit: hardware
 * @end */
void imgp_client_submit_c_job(ImgpClient *self, uint32_t *req)
{
    struct {
        uint32_t uStack_24;
        uint32_t uStack_20;
        uint16_t uStack_1c;
        uint16_t uStack_1a;
        uint16_t uStack_18;
        uint16_t uStack_16;
        uint16_t uStack_14;
        uint16_t uStack_12;
        uint16_t uStack_10;
        uint16_t uStack_e;
        uint32_t uStack_c;
    } _cfg_24;

    _cfg_24.uStack_24 = req[0];
    _cfg_24.uStack_20 = req[1];
    _cfg_24.uStack_1c = *(uint16_t *)(req + 2);
    _cfg_24.uStack_1a = *(uint16_t *)((uintptr_t)req + 10);
    _cfg_24.uStack_18 = *(uint16_t *)(req + 3);
    _cfg_24.uStack_16 = *(uint16_t *)((uintptr_t)req + 0xe);
    _cfg_24.uStack_14 = *(uint16_t *)(req + 4);
    _cfg_24.uStack_12 = *(uint16_t *)((uintptr_t)req + 0x12);
    _cfg_24.uStack_10 = *(uint16_t *)(req + 5);
    _cfg_24.uStack_e  = *(uint16_t *)((uintptr_t)req + 0x16);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_a_blit_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (char *)&self->listener,
                                      &_cfg_24.uStack_24);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_24.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));
}

/* @k10d imgp_client_submit_b_job @ 0x104fd514
 * name: verified (submit single synchronous IMGP-B job via imgp_b_program_and_start_104fe680)
 * unit: hardware
 * @end */
void imgp_client_submit_b_job(ImgpClient *self, uint32_t *req)
{
    struct {
        uint32_t uStack_1c;
        uint16_t uStack_18;
        uint16_t uStack_16;
        uint16_t uStack_14;
        uint16_t uStack_12;
        uint16_t uStack_10;
        uint16_t uStack_e;
        uint32_t uStack_c;
    } _cfg_1c;

    _cfg_1c.uStack_1c = req[0];
    _cfg_1c.uStack_18 = *(uint16_t *)(req + 1);
    _cfg_1c.uStack_16 = *(uint16_t *)((uintptr_t)req + 6);
    _cfg_1c.uStack_14 = *(uint16_t *)(req + 2);
    _cfg_1c.uStack_12 = *(uint16_t *)((uintptr_t)req + 10);
    _cfg_1c.uStack_10 = *(uint16_t *)(req + 3);
    _cfg_1c.uStack_e  = *(uint16_t *)((uintptr_t)req + 0xe);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_a_fill_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (char *)&self->listener,
                                      &_cfg_1c.uStack_1c);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_1c.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));
}

/* @k10d imgp_client_submit_c_split_job @ 0x104fd5b6
 * name: verified (submit IMGP-C job, splitting into two half-height passes when height > 0x1000)
 * unit: hardware
 * @end */
void imgp_client_submit_c_split_job(ImgpClient *self, uint32_t *req)
{
    struct {
        uint32_t uStack_50;
        uint16_t uStack_4c;
        uint16_t uStack_4a;
        uint16_t uStack_48;
        uint16_t uStack_46;
        uint16_t uStack_44;
        int32_t  iStack_40;
        int32_t  iStack_3c;
        int32_t  iStack_38;
        uint32_t uStack_34;
        uint16_t uStack_30;
        uint16_t uStack_2e;
        uint16_t uStack_2c;
        uint16_t uStack_2a;
        uint16_t uStack_28;
        uint16_t uStack_26;
        uint16_t uStack_24;
        uint16_t uStack_22;
        uint16_t uStack_20;
        uint16_t uStack_1e;
        uint16_t uStack_1c;
        uint16_t uStack_1a;
        uint8_t  uStack_18;
        uint8_t  uStack_17;
        uint32_t uStack_14;
        uint32_t uStack_10;
        uint32_t uStack_c;
    } _cfg_50;

    _cfg_50.uStack_50 = 1U;
    switch (*req) {
    case 0:
        _cfg_50.uStack_50 = 0U;
        break;
    case 1:
        _cfg_50.uStack_50 = 1U;
        break;
    case 2:
        _cfg_50.uStack_50 = 2U;
        break;
    case 3:
        _cfg_50.uStack_50 = 3U;
        break;
    case 4:
        _cfg_50.uStack_50 = 4U;
        break;
    case 5:
        _cfg_50.uStack_50 = 5U;
        break;
    case 6:
        _cfg_50.uStack_50 = 6U;
        break;
    case 7:
        _cfg_50.uStack_50 = 7U;
        break;
    case 8:
        _cfg_50.uStack_50 = 8U;
        break;
    case 9:
        _cfg_50.uStack_50 = 9U;
        break;
    }
    _cfg_50.uStack_4c = *(uint16_t *)(req + 1);
    if (*(ushort *)((uintptr_t)req + 6) < 0x1001) {
        _cfg_50.uStack_4a = *(uint16_t *)((uintptr_t)req + 6);
        _cfg_50.uStack_48 = *(uint16_t *)(req + 2);
        _cfg_50.uStack_46 = *(uint16_t *)((uintptr_t)req + 10);
        _cfg_50.uStack_44 = *(uint16_t *)(req + 3);
        _cfg_50.iStack_40 = (int32_t)req[4];
        _cfg_50.iStack_3c = (int32_t)req[5];
        _cfg_50.iStack_38 = (int32_t)req[6];
        _cfg_50.uStack_34 = req[7];
        _cfg_50.uStack_30 = *(uint16_t *)(req + 8);
        _cfg_50.uStack_2e = *(uint16_t *)((uintptr_t)req + 0x22);
        _cfg_50.uStack_2c = *(uint16_t *)(req + 9);
        _cfg_50.uStack_2a = *(uint16_t *)((uintptr_t)req + 0x26);
        _cfg_50.uStack_28 = *(uint16_t *)(req + 10);
        _cfg_50.uStack_26 = *(uint16_t *)((uintptr_t)req + 0x2a);
        _cfg_50.uStack_24 = *(uint16_t *)(req + 0xb);
        _cfg_50.uStack_22 = *(uint16_t *)((uintptr_t)req + 0x2e);
        _cfg_50.uStack_20 = *(uint16_t *)(req + 0xc);
        _cfg_50.uStack_1e = *(uint16_t *)((uintptr_t)req + 0x32);
        _cfg_50.uStack_1c = *(uint16_t *)(req + 0xd);
        _cfg_50.uStack_1a = *(uint16_t *)((uintptr_t)req + 0x36);
        _cfg_50.uStack_18 = *(uint8_t *)(req + 0xe);
        _cfg_50.uStack_17 = *(uint8_t *)((uintptr_t)req + 0x39);
        _cfg_50.uStack_14 = req[0xf];
        rtos_event_flag_clear(&self->done_flag, 0x1U);
        imgp_sched_c_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (char *)&self->listener,
                                          (int *)&_cfg_50.uStack_50);
        rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_50.uStack_10, _DAT_105a2af0/*ROM*/);
    } else {
        _cfg_50.uStack_4a = (uint16_t)((int)(uint)*(ushort *)((uintptr_t)req + 6) >> 1);
        _cfg_50.uStack_48 = *(uint16_t *)(req + 2);
        _cfg_50.uStack_46 = *(uint16_t *)((uintptr_t)req + 10);
        _cfg_50.uStack_44 = *(uint16_t *)(req + 3);
        _cfg_50.iStack_40 = (int32_t)req[4];
        _cfg_50.iStack_3c = (int32_t)req[5];
        _cfg_50.iStack_38 = (int32_t)req[6];
        _cfg_50.uStack_34 = req[7];
        _cfg_50.uStack_30 = *(uint16_t *)(req + 8);
        _cfg_50.uStack_2e = *(uint16_t *)((uintptr_t)req + 0x22);
        _cfg_50.uStack_2c = *(uint16_t *)(req + 9);
        _cfg_50.uStack_2a = *(uint16_t *)((uintptr_t)req + 0x26);
        _cfg_50.uStack_28 = *(uint16_t *)(req + 10);
        _cfg_50.uStack_26 = *(uint16_t *)((uintptr_t)req + 0x2a);
        _cfg_50.uStack_24 = *(uint16_t *)(req + 0xb);
        _cfg_50.uStack_22 = *(uint16_t *)((uintptr_t)req + 0x2e);
        _cfg_50.uStack_20 = *(uint16_t *)(req + 0xc);
        _cfg_50.uStack_1e = *(uint16_t *)((uintptr_t)req + 0x32);
        _cfg_50.uStack_1c = *(uint16_t *)(req + 0xd);
        _cfg_50.uStack_1a = *(uint16_t *)((uintptr_t)req + 0x36);
        _cfg_50.uStack_18 = *(uint8_t *)(req + 0xe);
        _cfg_50.uStack_17 = *(uint8_t *)((uintptr_t)req + 0x39);
        _cfg_50.uStack_14 = req[0xf];
        rtos_event_flag_clear(&self->done_flag, 1U);
        imgp_sched_c_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (char *)&self->listener,
                                          (int *)&_cfg_50.uStack_50);
        rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_50.uStack_c, _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear(&self->done_flag, 1U);
        imgp_sched_c_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));

        _cfg_50.uStack_4c = *(uint16_t *)(req + 1);
        _cfg_50.uStack_4a = (uint16_t)((int)(uint)*(ushort *)((uintptr_t)req + 6) >> 1);
        _cfg_50.uStack_48 = *(uint16_t *)(req + 2);
        _cfg_50.uStack_46 = *(uint16_t *)((uintptr_t)req + 10);
        _cfg_50.uStack_44 = *(uint16_t *)(req + 3);
        _cfg_50.iStack_40 = (int32_t)req[4] +
            (((int)((uint)*(ushort *)(req + 2) * (uint)*(ushort *)((uintptr_t)req + 6)) / 2) * 3) / 2;
        _cfg_50.iStack_3c = (int32_t)req[5] +
            (((int)((uint)*(ushort *)((uintptr_t)req + 10) * (uint)*(ushort *)((uintptr_t)req + 6)) / 2) * 3) / 2;
        _cfg_50.iStack_38 = (int32_t)req[6] +
            (((int)((uint)*(ushort *)(req + 3) * (uint)*(ushort *)((uintptr_t)req + 6)) / 2) * 3) / 2;
        _cfg_50.uStack_34 = req[7];
        _cfg_50.uStack_30 = *(uint16_t *)(req + 8);
        _cfg_50.uStack_2e = *(uint16_t *)((uintptr_t)req + 0x22);
        _cfg_50.uStack_2c = *(uint16_t *)(req + 9);
        _cfg_50.uStack_2a = *(uint16_t *)((uintptr_t)req + 0x26);
        _cfg_50.uStack_28 = *(uint16_t *)(req + 10);
        _cfg_50.uStack_26 = *(uint16_t *)((uintptr_t)req + 0x2a);
        _cfg_50.uStack_24 = *(uint16_t *)(req + 0xb);
        _cfg_50.uStack_22 = *(uint16_t *)((uintptr_t)req + 0x2e);
        _cfg_50.uStack_20 = *(uint16_t *)(req + 0xc);
        _cfg_50.uStack_1e = *(uint16_t *)((uintptr_t)req + 0x32);
        _cfg_50.uStack_1c = *(uint16_t *)(req + 0xd);
        _cfg_50.uStack_1a = *(uint16_t *)((uintptr_t)req + 0x36);
        _cfg_50.uStack_18 = *(uint8_t *)(req + 0xe);
        _cfg_50.uStack_17 = *(uint8_t *)((uintptr_t)req + 0x39);
        _cfg_50.uStack_14 = req[0xf];
        rtos_event_flag_clear(&self->done_flag, 1U);
        imgp_sched_c_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (char *)&self->listener,
                                          (int *)&_cfg_50.uStack_50);
        rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_50.uStack_c, _DAT_105a2af0/*ROM*/);
    }
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));
}

/* @k10d imgp_client_submit_isp_packet_job @ 0x104fd968
 * name: verified (submit synchronous 0x60-byte ISP packet engine job via isp_packet_engine @ +0x28)
 * unit: hardware
 * @end */
void imgp_client_submit_isp_packet_job(ImgpClient *self, uint32_t *req)
{
    struct {
        uint32_t uStack_74;
        uint32_t uStack_70;
        uint32_t uStack_6c;
        uint32_t uStack_68;
        uint32_t uStack_64;
        uint32_t uStack_60;
        uint32_t uStack_5c;
        uint32_t uStack_58;
        uint32_t uStack_54;
        uint16_t uStack_50;
        uint16_t uStack_4e;
        uint16_t uStack_4c;
        uint16_t uStack_4a;
        uint16_t uStack_48;
        uint16_t uStack_46;
        uint16_t uStack_44;
        uint16_t uStack_42;
        uint16_t uStack_40;
        uint16_t uStack_3e;
        uint16_t uStack_3c;
        uint16_t uStack_3a;
        uint16_t uStack_38;
        uint16_t uStack_36;
        uint16_t uStack_34;
        uint16_t uStack_32;
        uint16_t uStack_30;
        uint16_t uStack_2e;
        uint32_t uStack_2c;
        uint8_t  uStack_28;
        uint8_t  uStack_27;
        uint8_t  uStack_26;
        uint8_t  uStack_25;
        uint16_t uStack_24;
        uint16_t uStack_22;
        uint16_t uStack_20;
        uint16_t uStack_1e;
        uint32_t uStack_1c;
        uint32_t uStack_18;
        uint32_t uStack_14;
        uint32_t uStack_10;
        uint32_t uStack_c;
    } _cfg_74;

    _cfg_74.uStack_74 = 0U;
    switch (*req) {
    case 0:
        _cfg_74.uStack_74 = 0U;
        break;
    case 1:
        _cfg_74.uStack_74 = 1U;
        break;
    case 2:
        _cfg_74.uStack_74 = 2U;
        break;
    case 3:
        _cfg_74.uStack_74 = 3U;
        break;
    case 4:
        _cfg_74.uStack_74 = 4U;
        break;
    case 5:
        _cfg_74.uStack_74 = 5U;
        break;
    case 6:
        _cfg_74.uStack_74 = 6U;
        break;
    case 7:
        _cfg_74.uStack_74 = 7U;
        break;
    case 8:
        _cfg_74.uStack_74 = 8U;
        break;
    case 9:
        _cfg_74.uStack_74 = 9U;
        break;
    case 10:
        _cfg_74.uStack_74 = 10U;
        break;
    case 0xb:
        _cfg_74.uStack_74 = 0xbU;
        break;
    case 0xc:
        _cfg_74.uStack_74 = 0xcU;
        break;
    case 0xd:
        _cfg_74.uStack_74 = 0xdU;
        break;
    case 0xe:
        _cfg_74.uStack_74 = 0xeU;
        break;
    case 0xf:
        _cfg_74.uStack_74 = 0xfU;
        break;
    case 0x10:
        _cfg_74.uStack_74 = 0x10U;
        break;
    case 0x11:
        _cfg_74.uStack_74 = 0x11U;
        break;
    }
    _cfg_74.uStack_70 = req[1];
    _cfg_74.uStack_6c = req[2];
    _cfg_74.uStack_68 = req[3];
    _cfg_74.uStack_64 = req[4];
    _cfg_74.uStack_60 = req[5];
    _cfg_74.uStack_5c = req[6];
    _cfg_74.uStack_58 = req[7];
    _cfg_74.uStack_54 = req[8];
    _cfg_74.uStack_50 = *(uint16_t *)(req + 9);
    _cfg_74.uStack_4e = *(uint16_t *)((uintptr_t)req + 0x26);
    _cfg_74.uStack_4c = *(uint16_t *)(req + 10);
    _cfg_74.uStack_4a = *(uint16_t *)((uintptr_t)req + 0x2a);
    _cfg_74.uStack_48 = *(uint16_t *)(req + 0xb);
    _cfg_74.uStack_46 = *(uint16_t *)((uintptr_t)req + 0x2e);
    _cfg_74.uStack_44 = *(uint16_t *)(req + 0xc);
    _cfg_74.uStack_42 = *(uint16_t *)((uintptr_t)req + 0x32);
    _cfg_74.uStack_40 = *(uint16_t *)(req + 0xd);
    _cfg_74.uStack_3e = *(uint16_t *)((uintptr_t)req + 0x36);
    _cfg_74.uStack_34 = *(uint16_t *)(req + 0x10);
    _cfg_74.uStack_32 = *(uint16_t *)((uintptr_t)req + 0x42);
    _cfg_74.uStack_30 = *(uint16_t *)(req + 0x11);
    _cfg_74.uStack_2e = *(uint16_t *)((uintptr_t)req + 0x46);
    _cfg_74.uStack_2c = req[0x12];
    _cfg_74.uStack_3c = *(uint16_t *)(req + 0xe);
    _cfg_74.uStack_3a = *(uint16_t *)((uintptr_t)req + 0x3a);
    _cfg_74.uStack_38 = *(uint16_t *)(req + 0xf);
    _cfg_74.uStack_36 = *(uint16_t *)((uintptr_t)req + 0x3e);
    _cfg_74.uStack_28 = *(uint8_t *)(req + 0x13);
    _cfg_74.uStack_27 = *(uint8_t *)((uintptr_t)req + 0x4d);
    _cfg_74.uStack_26 = *(uint8_t *)((uintptr_t)req + 0x4e);
    _cfg_74.uStack_25 = *(uint8_t *)((uintptr_t)req + 0x4f);
    _cfg_74.uStack_24 = *(uint16_t *)(req + 0x14);
    _cfg_74.uStack_22 = *(uint16_t *)((uintptr_t)req + 0x52);
    _cfg_74.uStack_20 = *(uint16_t *)(req + 0x15);
    _cfg_74.uStack_1e = *(uint16_t *)((uintptr_t)req + 0x56);
    _cfg_74.uStack_1c = req[0x16];
    _cfg_74.uStack_18 = req[0x17];
    _cfg_74.uStack_14 = req[0x18];
    _cfg_74.uStack_10 = req[0x19];
    rtos_event_flag_clear(&self->done_flag, 1U);
    prime_rescon_sched_start_packed((PrimeResconSched *)(uintptr_t)self->isp_packet_engine, 1, (char *)&self->listener,
                                     &_cfg_74.uStack_74);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_74.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)self->isp_packet_engine, 1);
}

/* @k10d imgp_client_submit_a_status_job @ 0x104fdbb8
 * name: verified (submit IMGP-A mode-3 status/histogram job & copy 256B block to caller)
 * unit: hardware
 * @end */
void imgp_client_submit_a_status_job(ImgpClient *self, uint32_t *req)
{
    struct {
        uint32_t uStack_38;
        uint32_t uStack_34;
        uint32_t uStack_30;
        uint16_t uStack_2c;
        uint16_t uStack_2a;
        uint16_t uStack_28;
        uint16_t uStack_26;
        uint16_t uStack_24;
        uint16_t uStack_22;
        uint16_t uStack_20;
        uint16_t uStack_1e;
        uint16_t uStack_1c;
        uint16_t uStack_1a;
        uint16_t uStack_18;
        uint32_t uStack_14;
        uint32_t uStack_10;
        uint32_t uStack_c;
    } _cfg_38;
    int32_t iVar1;
    uint32_t uVar2;
    uint32_t *puVar3;
    uint32_t *puVar4;

    _cfg_38.uStack_30 = 0U;
    _cfg_38.uStack_26 = 0U;
    _cfg_38.uStack_24 = 0U;
    _cfg_38.uStack_22 = 0U;
    _cfg_38.uStack_20 = 0U;
    _cfg_38.uStack_1e = 0U;
    _cfg_38.uStack_1c = 0U;
    _cfg_38.uStack_38 = 3U;
    _cfg_38.uStack_34 = req[0];
    _cfg_38.uStack_28 = *(uint16_t *)(req + 1);
    _cfg_38.uStack_2c = *(uint16_t *)((uintptr_t)req + 6);
    _cfg_38.uStack_2a = *(uint16_t *)(req + 2);
    _cfg_38.uStack_1a = *(uint16_t *)((uintptr_t)req + 0x12);
    _cfg_38.uStack_18 = *(uint16_t *)(req + 5);
    _cfg_38.uStack_14 = req[6];
    _cfg_38.uStack_10 = req[7];
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_a_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (char *)&self->listener,
                                      &_cfg_38.uStack_38);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_38.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    uVar2 = imgp_sched_a_get_opt((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler));
    *(short *)(req + 4) = (short)uVar2;
    puVar4 = (uint32_t *)(uintptr_t)req[3];
    if (puVar4 != (uint32_t *)0) {
        puVar3 = (uint32_t *)(uintptr_t)imgp_sched_a_get_lut_base((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler));
        iVar1 = 0x3f;
        do {
            *puVar4   = *puVar3;
            puVar4[1] = puVar3[1];
            puVar4[2] = puVar3[2];
            puVar4[3] = puVar3[3];
            puVar4    = puVar4 + 4;
            iVar1     = iVar1 - 1;
            puVar3    = puVar3 + 4;
        } while (-1 < iVar1);
    }
    imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));
}

/* @k10d imgp_client_submit_optional_pair @ 0x104fdcc8
 * name: verified (dispatch up to two optional split IMGP-C jobs gated by byte flags +8/+9)
 * unit: hardware
 * @end */
void imgp_client_submit_optional_pair(ImgpClient *self, uint32_t *req)
{
    if (*(char *)(req + 2) != '\0') {
        imgp_client_submit_c_split_job(self, (uint32_t *)(uintptr_t)req[0]);
    }
    if (*(char *)((uintptr_t)req + 9) != '\0') {
        imgp_client_submit_c_split_job(self, (uint32_t *)(uintptr_t)req[1]);
    }
}

/* @k10d imgp_client_run_two_pass_c_job @ 0x104fdcf4
 * name: verified (execute two-pass IMGP-C filter + blend pipeline)
 * unit: hardware
 * @end */
void imgp_client_run_two_pass_c_job(ImgpClient *self, uintptr_t req_raw)
{
    struct {
        uint32_t  uStack_4c;
        uint16_t  uStack_48;
        uint16_t  uStack_46;
        uint16_t  uStack_44;
        uint16_t  uStack_42;
        uint16_t  uStack_40;
        uint32_t  uStack_3c;
        uint32_t  uStack_38;
        uint32_t  uStack_34;
        uint32_t  uStack_30;
        uint16_t  uStack_2c;
        uint16_t  uStack_2a;
        uint16_t  uStack_28;
        uint16_t  uStack_26;
        uint16_t  uStack_24;
        uint16_t  uStack_22;
        uint16_t  uStack_20;
        uint16_t  uStack_1e;
        uint16_t  uStack_1c;
        uint16_t  uStack_1a;
        uint16_t  uStack_18;
        uint16_t  uStack_16;
        uint8_t   uStack_14;
        uint8_t   uStack_13;
        uint16_t *puStack_10;
        uint32_t  uStack_c;
    } _cfg_4c;
    uint32_t uVar2 = *(uint32_t *)(req_raw + 0x10);
    uint32_t uVar3 = *(uint32_t *)(req_raw + 0x14);
    uint32_t uVar4 = *(uint32_t *)(req_raw + 0x18);
    uint16_t auStack_54[4];

    _cfg_4c.uStack_14 = 0U;
    _cfg_4c.uStack_38 = 0U;
    _cfg_4c.uStack_2c = 0x80U;
    _cfg_4c.uStack_2a = 0x80U;
    _cfg_4c.uStack_28 = 0x80U;
    _cfg_4c.uStack_26 = 0x80U;
    _cfg_4c.uStack_24 = 0x80U;
    _cfg_4c.uStack_22 = 0x80U;
    _cfg_4c.uStack_20 = 0x80U;
    _cfg_4c.uStack_1e = 0x80U;
    _cfg_4c.uStack_1c = 0x80U;
    _cfg_4c.uStack_1a = 0x80U;
    _cfg_4c.uStack_13 = 1U;
    _cfg_4c.uStack_4c = 8U;
    _cfg_4c.uStack_48 = *(uint16_t *)(req_raw + 4);
    _cfg_4c.uStack_46 = *(uint16_t *)(req_raw + 6);
    _cfg_4c.uStack_44 = *(uint16_t *)(req_raw + 8);
    _cfg_4c.uStack_42 = *(uint16_t *)(req_raw + 10);
    _cfg_4c.uStack_40 = *(uint16_t *)(req_raw + 0xc);
    _cfg_4c.uStack_30 = *(uint32_t *)(req_raw + 0x1c);
    _cfg_4c.uStack_18 = 0x10U;
    _cfg_4c.uStack_16 = 0x10U;
    auStack_54[0] = 0x20U;
    auStack_54[1] = 8U;
    auStack_54[2] = 8U;
    auStack_54[3] = 0U;
    _cfg_4c.puStack_10 = &auStack_54[0];
    _cfg_4c.uStack_3c  = uVar2;
    _cfg_4c.uStack_34  = uVar3;
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (char *)&self->listener,
                                      (int *)&_cfg_4c.uStack_4c);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_4c.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));

    _cfg_4c.uStack_4c = 1U;
    _cfg_4c.uStack_48 = *(uint16_t *)(req_raw + 4);
    _cfg_4c.uStack_46 = *(uint16_t *)(req_raw + 6);
    _cfg_4c.uStack_44 = *(uint16_t *)(req_raw + 8);
    _cfg_4c.uStack_42 = *(uint16_t *)(req_raw + 10);
    _cfg_4c.uStack_40 = *(uint16_t *)(req_raw + 0xc);
    _cfg_4c.uStack_30 = *(uint32_t *)(req_raw + 0x1c);
    _cfg_4c.uStack_2c = 0x80U;
    _cfg_4c.uStack_2a = 0x80U;
    _cfg_4c.uStack_28 = 0U;
    _cfg_4c.uStack_26 = 0x80U;
    _cfg_4c.uStack_24 = 0x80U;
    _cfg_4c.uStack_22 = 0U;
    _cfg_4c.uStack_20 = 0x80U;
    _cfg_4c.uStack_1e = 0U;
    _cfg_4c.uStack_1c = 0U;
    _cfg_4c.uStack_1a = 0x80U;
    _cfg_4c.uStack_18 = 0xfffU;
    _cfg_4c.uStack_16 = 0xfffU;
    _cfg_4c.uStack_3c = uVar2;
    _cfg_4c.uStack_38 = uVar3;
    _cfg_4c.uStack_34 = uVar4;
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (char *)&self->listener,
                                      (int *)&_cfg_4c.uStack_4c);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_4c.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));
}

/* @k10d imgp_client_run_four_pass_c_job @ 0x104fdea6
 * name: verified (execute four-pass IMGP-C blur + composite pipeline)
 * unit: hardware
 * @end */
void imgp_client_run_four_pass_c_job(ImgpClient *self, uintptr_t req_raw)
{
    struct {
        uint32_t  uStack_4c;
        uint16_t  uStack_48;
        uint16_t  uStack_46;
        uint16_t  uStack_44;
        uint16_t  uStack_42;
        uint16_t  uStack_40;
        int32_t   iStack_3c;
        int32_t   iStack_38;
        int32_t   iStack_34;
        uint32_t  uStack_30;
        uint16_t  uStack_2c;
        uint16_t  uStack_2a;
        uint16_t  uStack_28;
        uint16_t  uStack_26;
        uint16_t  uStack_24;
        uint16_t  uStack_22;
        uint16_t  uStack_20;
        uint16_t  uStack_1e;
        uint16_t  uStack_1c;
        uint16_t  uStack_1a;
        uint16_t  uStack_18;
        uint16_t  uStack_16;
        uint8_t   uStack_14;
        uint8_t   uStack_13;
        uint16_t *puStack_10;
        uint32_t  uStack_c;
    } _cfg_4c;
    uint32_t uVar1 = *(uint32_t *)(req_raw + 0x10);
    int32_t  iVar2 = *(int32_t *)(req_raw + 0x14);
    uint32_t uVar3 = *(uint32_t *)(req_raw + 0x18);
    uint16_t auStack_54[4];

    _cfg_4c.iStack_38 = 0;
    _cfg_4c.uStack_2c = 0x80U;
    _cfg_4c.uStack_2a = 0x80U;
    _cfg_4c.uStack_28 = 0x80U;
    _cfg_4c.uStack_26 = 0x80U;
    _cfg_4c.uStack_24 = 0x80U;
    _cfg_4c.uStack_22 = 0x80U;
    _cfg_4c.uStack_20 = 0x80U;
    _cfg_4c.uStack_1e = 0x80U;
    _cfg_4c.uStack_1c = 0x80U;
    _cfg_4c.uStack_1a = 0x80U;
    _cfg_4c.uStack_14 = 0U;
    _cfg_4c.uStack_13 = 1U;
    _cfg_4c.uStack_4c = 8U;
    _cfg_4c.uStack_48 = *(uint16_t *)(req_raw + 4);
    _cfg_4c.uStack_46 = *(uint16_t *)(req_raw + 6);
    _cfg_4c.uStack_44 = *(uint16_t *)(req_raw + 8);
    _cfg_4c.uStack_42 = *(uint16_t *)(req_raw + 10);
    _cfg_4c.uStack_40 = *(uint16_t *)(req_raw + 0xc);
    _cfg_4c.uStack_30 = *(uint32_t *)(req_raw + 0x1c);
    _cfg_4c.uStack_18 = 0xfffU;
    _cfg_4c.uStack_16 = 0xfffU;
    auStack_54[0] = 8U;
    auStack_54[1] = 7U;
    auStack_54[2] = 7U;
    auStack_54[3] = 7U;
    _cfg_4c.puStack_10 = &auStack_54[0];
    _cfg_4c.iStack_3c  = (int32_t)uVar1;
    _cfg_4c.iStack_34  = iVar2 + 0x40;
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (void *)&self->listener,
                                      (int *)&_cfg_4c.uStack_4c);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_4c.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));

    _cfg_4c.iStack_38 = 0;
    _cfg_4c.iStack_3c = iVar2 + 0x40;
    _cfg_4c.iStack_34 = iVar2 + 0x20;
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (void *)&self->listener,
                                      (int *)&_cfg_4c.uStack_4c);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_4c.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));

    _cfg_4c.iStack_38 = 0;
    _cfg_4c.iStack_3c = iVar2 + 0x20;
    _cfg_4c.iStack_34 = iVar2;
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (void *)&self->listener,
                                      (int *)&_cfg_4c.uStack_4c);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_4c.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));

    _cfg_4c.uStack_4c = 1U;
    _cfg_4c.uStack_48 = *(uint16_t *)(req_raw + 4);
    _cfg_4c.uStack_46 = *(uint16_t *)(req_raw + 6);
    _cfg_4c.uStack_44 = *(uint16_t *)(req_raw + 8);
    _cfg_4c.uStack_42 = *(uint16_t *)(req_raw + 10);
    _cfg_4c.uStack_40 = *(uint16_t *)(req_raw + 0xc);
    _cfg_4c.uStack_30 = *(uint32_t *)(req_raw + 0x1c);
    _cfg_4c.uStack_2c = 0x40U;
    _cfg_4c.uStack_2a = 0x40U;
    _cfg_4c.uStack_28 = 0x40U;
    _cfg_4c.uStack_26 = 0x40U;
    _cfg_4c.uStack_24 = 0x40U;
    _cfg_4c.uStack_22 = 0x40U;
    _cfg_4c.uStack_20 = 0x40U;
    _cfg_4c.uStack_1e = 0x40U;
    _cfg_4c.uStack_1c = 0x40U;
    _cfg_4c.uStack_1a = 0x40U;
    _cfg_4c.uStack_18 = 0xfffU;
    _cfg_4c.iStack_3c = (int32_t)uVar1;
    _cfg_4c.iStack_38 = iVar2;
    _cfg_4c.iStack_34 = (int32_t)uVar3;
    _cfg_4c.uStack_16 = _cfg_4c.uStack_18;
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_start((ImgpEngineScheduler *)(uintptr_t)((int)self->imgp_scheduler), (void *)&self->listener,
                                      (int *)&_cfg_4c.uStack_4c);
    rtos_event_flag_wait_or(&self->done_flag, 1U, &_cfg_4c.uStack_c, _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear(&self->done_flag, 1U);
    imgp_sched_c_stop((ImgpEngineScheduler *)(uintptr_t)((uint32_t)self->imgp_scheduler));
}
