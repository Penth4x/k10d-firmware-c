#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"
#include "rtos_semaphore.h"

/* @k10d cls_105a2bf8_new @ 0x10459e94
 * name: verified (RtosSemaphore constructor; 0x8 bytes, vtable 0x105a2bf8)
 * unit: rtos
 * @end */
void rtos_semaphore_new(RtosSemaphore *self)
{
    if ((self != (RtosSemaphore *)0) ||
        (self = (RtosSemaphore *)heap_alloc((void *)sizeof(RtosSemaphore)), self != (RtosSemaphore *)0)) {
        self->vtable = (uint32_t)&DAT_105a2bf8/*ROM*/;
        self->sem_id = 0;
    }
}

/* @k10d cls_105a2bf8_delete @ 0x10459eba
 * name: verified (RtosSemaphore deleting destructor)
 * unit: rtos
 * @end */
void rtos_semaphore_delete(RtosSemaphore *self, uint32_t flags)
{
    if ((self != (RtosSemaphore *)0) &&
        (self->vtable = (uint32_t)&DAT_105a2bf8/*ROM*/, (flags & 1U) != 0U)) {
        heap_free((void *)self);
    }
}

/* @k10d forward_three_args_to_helper_10459edc @ 0x10459edc
 * name: verified (RtosSemaphore auto-ID create wrapper -> rtos_semaphore_create(self, 0, ...))
 * unit: rtos
 * @end */
void rtos_semaphore_create_auto(RtosSemaphore *self, uint32_t init_cnt, uint32_t max_cnt)
{
    rtos_semaphore_create(self, 0, init_cnt, max_cnt);
}

/* @k10d sig_sem_obj @ 0x10459eec
 * name: verified (RtosSemaphore::signal via kernel sig_sem 0x10010b38; true on E_OK)
 * unit: rtos
 * @end */
bool rtos_semaphore_signal(RtosSemaphore *self)
{
    int kernel_ret = __trap_kernel_sig_sem((int)(int16_t)self->sem_id);
    return kernel_ret == 0;
}

/* @k10d twai_sem_obj @ 0x10459f06
 * name: verified (RtosSemaphore::wait_timed via kernel twai_sem 0x100113dc; true on E_OK)
 * unit: rtos
 * @end */
bool rtos_semaphore_wait_timed(RtosSemaphore *self, int timeout)
{
    int kernel_ret;
    int sem_id = (int)(int16_t)self->sem_id;

    if (timeout < 0) {
        kernel_ret = __trap_kernel_twai_sem(sem_id, 0xffffffffU);
    } else {
        kernel_ret = __trap_kernel_twai_sem(sem_id, (uint32_t)timeout);
    }
    return kernel_ret == 0;
}

/* @k10d wait_sem_obj @ 0x10459f36
 * name: verified (RtosSemaphore::query_count via kernel ref_sem; preserves B-13 contiguous desc fix)
 * unit: rtos
 * @end */
uint32_t rtos_semaphore_query_count(RtosSemaphore *self)
{
    /* B-13 FIX (d329): contiguous 2-word descriptor {input@+0, result@+4} ascending. */
    uint32_t desc[2];

    desc[0] = (uint32_t)self->sem_id << 0x10;
    desc[1] = 0U;
    __trap_get_timeout_queue_entry((int)(int16_t)self->sem_id, (short *)desc);
    return desc[1];
}

/* @k10d settings_init @ 0x10459f5a
 * name: verified (RtosSemaphore::create via kernel acre_sem / cre_sem)
 * unit: rtos
 * @end */
int rtos_semaphore_create(RtosSemaphore *self, int sem_id, uint32_t init_cnt, uint32_t max_cnt)
{
    struct {
        uint32_t attr;
        uint32_t init_val;
        uint32_t max_val;
    } sem_cfg;
    int status;

    sem_cfg.attr = 0U;
    self->sem_id = sem_id;
    sem_cfg.init_val = init_cnt;
    sem_cfg.max_val = max_cnt;

    if (sem_id == 0) {
        status = __trap_find_free_queue_slot_1000da18(&sem_cfg.attr);
        if (0 < status) {
            self->sem_id = status;
            return status;
        }
    } else {
        status = __trap_validate_and_dispatch_event((int)(int16_t)sem_id, &sem_cfg.attr);
    }

    if (status == 0) {
        return 0;
    }
    if (status == -0x21) {
        return -1;
    }
    return -3;
}
