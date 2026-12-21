/*
 * RtosEventFlag (cls_105a2af8, 0x08 bytes) — uITRON event-flag wrapper class.
 * Consolidated from cpu/src/127_rtos_kernel_services/ (8 functions).
 */
#include "rtos_event_flag.h"
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"

/* @k10d cls_105a2af8_new @ 0x10459646
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a2af8; returns param_1)
 * unit: rtos
 * purpose:
 *   Constructor of RtosEventFlag (cls_105a2af8, 0x8 bytes).
 * @end */
RtosEventFlag *rtos_event_flag_new(RtosEventFlag *self)
{
    if ((self != (RtosEventFlag *)0) ||
        (self = (RtosEventFlag *)heap_alloc((void *)sizeof(RtosEventFlag)),
         self != (RtosEventFlag *)0)) {
        self->vtable = (uint32_t)&DAT_105a2af8/*ROM*/;
        self->flag_id = 0;
    }
    return self;
}

/* @k10d cls_105a2af8_delete @ 0x1045966c
 * name: verified (RtosEventFlag deleting destructor, vtable 0x105a2af8)
 * unit: rtos
 * @end */
void rtos_event_flag_delete(RtosEventFlag *self, uint32_t flags)
{
    if (self != (RtosEventFlag *)0) {
        self->vtable = (uint32_t)&DAT_105a2af8/*ROM*/;
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d wait_flg_obj @ 0x1045968e
 * name: verified (RtosEventFlag auto-ID creation wrapper: forwards to rtos_event_flag_create with flag_id=0)
 * unit: rtos
 * @end */
int32_t rtos_event_flag_create_auto(RtosEventFlag *self, uint32_t init_pattern)
{
    return rtos_event_flag_create(self, 0, init_pattern);
}

/* @k10d set_flg_obj @ 0x104596cc
 * name: verified (structural evidence: d313: FRN_LOG_FLG shows each call waking the matching wai_flg)
 * unit: rtos
 * purpose:
 *   Set event-flag bits (pattern in r5) on the flag object's ID via uITRON set_flg.
 * @end */
bool rtos_event_flag_set(RtosEventFlag *self, uint32_t pattern)
{
    int trap_ret = __trap_set_event_flag_bits((int)(short)self->flag_id, pattern);
    return trap_ret == 0;
}

/* @k10d eventflag_clr_flg @ 0x104596e6
 * name: verified (RtosEventFlag clear bits via uITRON clr_flg with ~clear_bits)
 * unit: rtos
 * @end */
bool rtos_event_flag_clear(RtosEventFlag *self, uint32_t clear_bits)
{
    int kernel_ret = __trap_clear_task_flag_bits((int)(short)self->flag_id, clear_bits ^ 0xffffffffU);
    return kernel_ret == 0;
}

/* @k10d eventflag_wai_flg @ 0x10459708
 * name: verified (RtosEventFlag TWF_ORW wait via kernel twai_flg with wfmode=1)
 * unit: rtos
 * @end */
bool rtos_event_flag_wait_or(RtosEventFlag *self, uint32_t pattern, uint32_t *out_pattern, int32_t timeout_ticks)
{
    int trap_ret;
    uint32_t local_result = 0U;

    if (timeout_ticks < 1) {
        timeout_ticks = (timeout_ticks < 0) ? -1 : 0;
    }

    if (out_pattern == (uint32_t *)0) {
        trap_ret = __trap_kernel_wai_flg_svc((int)(short)self->flag_id, pattern, 1, &local_result, timeout_ticks);
    } else {
        trap_ret = __trap_kernel_wai_flg_svc((int)(short)self->flag_id, pattern, 1, out_pattern, timeout_ticks);
    }
    return trap_ret == 0;
}

/* @k10d twai_flg_obj @ 0x1045975a
 * name: verified (structural evidence: d313: body converts timeout and calls kernel twai_flg 0x100112a4 with wfmode=0 TWF_ANDW)
 * unit: rtos
 * @end */
bool rtos_event_flag_wait_and(RtosEventFlag *self, uint32_t pattern, uint32_t *out_pattern, int32_t timeout_ticks)
{
    int trap_ret;
    uint32_t local_result = 0U;

    if (timeout_ticks < 1) {
        timeout_ticks = (timeout_ticks < 0) ? -1 : 0;
    }

    if (out_pattern == (uint32_t *)0) {
        trap_ret = __trap_kernel_wai_flg_svc((int)(short)self->flag_id, pattern, 0, &local_result, timeout_ticks);
    } else {
        trap_ret = __trap_kernel_wai_flg_svc((int)(short)self->flag_id, pattern, 0, out_pattern, timeout_ticks);
    }
    return trap_ret == 0;
}

/* @k10d alloc_or_acquire_heap_block @ 0x104597ac
 * name: verified (RtosEventFlag kernel acre_flg / cre_flg wrapper with 2-word c_flg descriptor {0x20000, init_pattern})
 * unit: rtos
 * @end */
int32_t rtos_event_flag_create(RtosEventFlag *self, int32_t flag_id, uint32_t init_pattern)
{
    int svc_result;
    /* Two-word kernel service descriptor: attr (0x20000) at +0, iflgptn at +4. */
    uint32_t kernel_desc[2];

    kernel_desc[0] = 0x20000U;
    self->flag_id = flag_id;
    kernel_desc[1] = init_pattern;
    if (flag_id == 0) {
        svc_result = __trap_find_free_tcb_slot_1000d770(kernel_desc);
        if (0 < svc_result) {
            self->flag_id = svc_result;
            return svc_result;
        }
    } else {
        svc_result = __trap_validate_task_id_and_flag((int)(short)flag_id, kernel_desc);
    }
    if (svc_result == 0) {
        return 0;
    }
    if (svc_result == -0x21) {
        return -1;
    }
    return -3;
}
