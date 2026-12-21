#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"
#include "rtos_mutex.h"

/* @k10d cls_105a2be0_new @ 0x10459d1c
 * name: verified (RtosMutex constructor; 0x8 bytes, vtable 0x105a2be0)
 * unit: rtos
 * @end */
void rtos_mutex_new(RtosMutex *self)
{
    if ((self != (RtosMutex *)0) ||
        (self = (RtosMutex *)heap_alloc((void *)sizeof(RtosMutex)), self != (RtosMutex *)0)) {
        self->vtable = (uint32_t)&DAT_105a2be0/*ROM*/;
        self->mtx_id = 0;
    }
}

/* @k10d cls_105a2be0_delete @ 0x10459d42
 * name: verified (RtosMutex deleting destructor)
 * unit: rtos
 * @end */
void rtos_mutex_delete(RtosMutex *self, uint32_t flags)
{
    if ((self != (RtosMutex *)0) &&
        (self->vtable = (uint32_t)&DAT_105a2be0/*ROM*/, (flags & 1U) != 0U)) {
        heap_free((void *)self);
    }
}

/* @k10d forward_three_args_to_helper_10459d64 @ 0x10459d64
 * name: verified (RtosMutex auto-ID create wrapper -> rtos_mutex_create(self, 0, ...))
 * unit: rtos
 * @end */
uint32_t rtos_mutex_create_auto(RtosMutex *self, uint32_t attr_type, uint32_t ceil_pri)
{
    return (uint32_t)rtos_mutex_create(self, 0, (int)attr_type, (uint16_t)ceil_pri);
}

/* @k10d call_kernel_with_short_id @ 0x10459d74
 * name: verified (RtosMutex::lock via kernel tloc_mtx(mtx_id, TMO_FEVR))
 * unit: rtos
 * @end */
void rtos_mutex_lock(RtosMutex *self)
{
    __trap_allocate_kernel_object_10010fe0((int)(int16_t)self->mtx_id, 0xffffffffU);
}

/* @k10d check_kernel_call_success_10459d88 @ 0x10459d88
 * name: verified (RtosMutex::unlock via kernel unl_mtx(mtx_id); true on E_OK)
 * unit: rtos
 * @end */
bool rtos_mutex_unlock(RtosMutex *self)
{
    int kernel_status = __trap_terminate_task_by_id_100114c0((int)(int16_t)self->mtx_id);
    return kernel_status == 0;
}

/* @k10d create_or_open_kernel_object @ 0x10459da2
 * name: verified (RtosMutex::create via kernel acre_mtx / cre_mtx)
 * unit: rtos
 * @end */
int rtos_mutex_create(RtosMutex *self, int mtx_id, int attr_type, uint16_t ceil_pri)
{
    int trap_ret;
    int result;
    uint16_t trap_desc[2];

    if (attr_type == 1) {
        trap_desc[0] = 0U;
    } else if (attr_type == 2) {
        trap_desc[0] = 1U;
    } else if (attr_type == 3) {
        trap_desc[0] = 2U;
    } else {
        if (attr_type != 4) {
            return -2;
        }
        trap_desc[0] = 3U;
    }
    self->mtx_id = mtx_id;
    trap_desc[1] = ceil_pri;
    if (mtx_id == 0) {
        trap_ret = __trap_find_free_queue_slot_1000d978(trap_desc);
        if (0 < trap_ret) {
            self->mtx_id = trap_ret;
            return trap_ret;
        }
    } else {
        trap_ret = __trap_validate_task_request((int)(int16_t)mtx_id, trap_desc);
    }
    result = 0;
    if (trap_ret != 0) {
        result = -3;
    }
    return result;
}
