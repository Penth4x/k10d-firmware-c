/*
 * MultiTimerIrqMux (cls_105a0920, 0x114 bytes) — IRQ 0x24 multi-timer mux.
 * Consolidated from cpu/src/126_companion_spi_driver/ (12 functions).
 */
#include "multi_timer_irq_mux.h"
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"

/* @k10d cls_105a0920_new @ 0x1043e3ea
 * name: verified (structural evidence: heap_alloc(0x114) when NULL; stores vtable 0x105a0920; returns param_1)
 * unit: hardware
 * @end */
MultiTimerIrqMux *multi_timer_irq_mux_new(MultiTimerIrqMux *self)
{
    if ((self != (MultiTimerIrqMux *)0) ||
        (self = (MultiTimerIrqMux *)heap_alloc((void *)sizeof(MultiTimerIrqMux)),
         self != (MultiTimerIrqMux *)0)) {
        irq_mux_driver_base_new(&self->base);
        self->base.base.vtable = 0x105a0920U/*ROM*/;
        self->base.irq_mux.vtable = 0x105a0950U/*ROM*/;
        rtos_mutex_new((RtosMutex *)(void *)&self->mutex);
    }
    return self;
}

/* @k10d cls_105a0920_delete @ 0x1043e43a
 * name: verified (structural evidence: stores vtable 0x105a0920 to *this; heap_free(this) under (param_2 & 1))
 * unit: hardware
 * @end */
void multi_timer_irq_mux_delete(MultiTimerIrqMux *self, uint32_t flags)
{
    if (self != (MultiTimerIrqMux *)0) {
        self->base.base.vtable = 0x105a0920U/*ROM*/;
        self->base.irq_mux.vtable = 0x105a0950U/*ROM*/;
        rtos_mutex_delete((RtosMutex *)(void *)&self->mutex, 2U);
        irq_mux_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d set_flag_at_offset_0x10c @ 0x1043e48c
 * name: verified (MultiTimerIrqMux vslot[2] init: creates embedded RTOS mutex with ceilpri 0x1f)
 * unit: hardware
 * @end */
uint32_t multi_timer_irq_mux_init(MultiTimerIrqMux *self)
{
    rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)((uint32_t *)&self->mutex), 1, 0x1f);
    return 1U;
}

/* @k10d return_true_stub_1043e4a8 @ 0x1043e4a8
 * name: verified (MultiTimerIrqMux vslot[3] start stub, returns 1)
 * unit: hardware
 * @end */
uint32_t multi_timer_irq_mux_start(void)
{
    return 1U;
}

/* @k10d empty_stub_1043e4ac @ 0x1043e4ac
 * name: verified (MultiTimerIrqMux stop no-op bare ret)
 * unit: hardware
 * @end */
uint32_t multi_timer_irq_mux_stop_noop(uint32_t self_raw)
{
    return self_raw;
}

/* @k10d dispatch_status_group_events @ 0x1043e4ae
 * name: verified (MultiTimerIrqMux IRQ 0x24 handler: dispatches events 0x31..0x3c across 3 timer groups)
 * unit: hardware
 * @end */
uint32_t multi_timer_irq_mux_irq_handler(MultiTimerIrqMux *self, int32_t irq_num)
{
    uint32_t ret = 0U;
    uint32_t active;

    if (irq_num == 0x24) {
        active = (_DAT_6b000014 ^ 0xffffffffU) & uRam6b000034;
        if ((active & 0x01000000U) != 0U) {
            if ((uRam5c00300a & 0x30U) == 0x30U) {
                ret = multi_timer_irq_mux_dispatch_event(self, 0x31, 0U);
            }
            if ((uRam5c003012 & 0x30U) == 0x30U) {
                ret = multi_timer_irq_mux_dispatch_event(self, 0x32, 0U);
            }
            if ((uRam5c00301a & 0x30U) == 0x30U) {
                ret = multi_timer_irq_mux_dispatch_event(self, 0x33, 0U);
            }
            if ((uRam5c003022 & 0x30U) == 0x30U) {
                ret = multi_timer_irq_mux_dispatch_event(self, 0x34, 0U);
            }
        }
        if ((active & 0x02000000U) != 0U) {
            if ((uRam5c00308a & 0x30U) == 0x30U) {
                ret = multi_timer_irq_mux_dispatch_event(self, 0x35, 0U);
            }
            if ((uRam5c003092 & 0x30U) == 0x30U) {
                ret = multi_timer_irq_mux_dispatch_event(self, 0x36, 0U);
            }
            if ((uRam5c00309a & 0x30U) == 0x30U) {
                ret = multi_timer_irq_mux_dispatch_event(self, 0x37, 0U);
            }
            if ((uRam5c0030a2 & 0x30U) == 0x30U) {
                ret = multi_timer_irq_mux_dispatch_event(self, 0x38, 0U);
            }
        }
        if ((active & 0x04000000U) != 0U) {
            if ((uRam5c00310a & 0x30U) == 0x30U) {
                ret = multi_timer_irq_mux_dispatch_event(self, 0x39, 0U);
            }
            if ((uRam5c003112 & 0x30U) == 0x30U) {
                ret = multi_timer_irq_mux_dispatch_event(self, 0x3a, 0U);
            }
            if ((uRam5c00311a & 0x30U) == 0x30U) {
                ret = multi_timer_irq_mux_dispatch_event(self, 0x3b, 0U);
            }
            if ((uRam5c003122 & 0x30U) == 0x30U) {
                ret = multi_timer_irq_mux_dispatch_event(self, 0x3c, 0U);
            }
        }
    }
    return ret;
}

/* @k10d dispatch_event_to_matching_handlers_1043e61e @ 0x1043e61e
 * name: verified (MultiTimerIrqMux: invokes vslot[2] on each of 32 registered handlers matching event_id)
 * unit: hardware
 * @end */
uint32_t multi_timer_irq_mux_dispatch_event(MultiTimerIrqMux *self, int32_t event_id, uint32_t arg)
{
    uint32_t ret = 0U;
    int i;

    for (i = 0; i < 32; i++) {
        if (((int32_t)(uintptr_t)self->base.irq_mux.contexts[i] == event_id) &&
            (self->base.irq_mux.listeners[i] != (void *)0)) {
            int *obj = (int *)self->base.irq_mux.listeners[i];
            vtbl_entry *vt = (vtbl_entry *)(uintptr_t)(*obj);
            ret = vt[2].fn((int)vt[2].adj + (int)(uintptr_t)obj, event_id, arg);
        }
    }
    return ret;
}

/* @k10d set_bit24_in_6b000014 @ 0x1043e6f0
 * name: verified (MultiTimerIrqMux: mask/unmask group 0 bit 24 in _DAT_6b000014 under mutex)
 * unit: hardware
 * @end */
void multi_timer_irq_mux_set_group0_mask(MultiTimerIrqMux *self, int32_t unmask)
{
    multi_timer_irq_mux_lock(self);
    if (unmask == 0) {
        _DAT_6b000014 |= 0x01000000U;
    } else {
        _DAT_6b000014 &= ~0x01000000U;
    }
    multi_timer_irq_mux_unlock(self);
}

/* @k10d set_bit29_in_6b000014 @ 0x1043e74a
 * name: verified (MultiTimerIrqMux: mask/unmask group 1 bit 25 in _DAT_6b000014 under mutex)
 * unit: hardware
 * @end */
void multi_timer_irq_mux_set_group1_mask(MultiTimerIrqMux *self, int32_t unmask)
{
    multi_timer_irq_mux_lock(self);
    if (unmask == 0) {
        _DAT_6b000014 |= 0x02000000U;
    } else {
        _DAT_6b000014 &= ~0x02000000U;
    }
    multi_timer_irq_mux_unlock(self);
}

/* @k10d set_bit26_in_6b000014 @ 0x1043e7a4
 * name: verified (MultiTimerIrqMux: mask/unmask group 2 bit 26 in _DAT_6b000014 under mutex)
 * unit: hardware
 * @end */
void multi_timer_irq_mux_set_group2_mask(MultiTimerIrqMux *self, int32_t unmask)
{
    multi_timer_irq_mux_lock(self);
    if (unmask == 0) {
        _DAT_6b000014 |= 0x04000000U;
    } else {
        _DAT_6b000014 &= ~0x04000000U;
    }
    multi_timer_irq_mux_unlock(self);
}

/* @k10d call_helper_on_struct_offset_0x10c_1043e7fe @ 0x1043e7fe
 * name: verified (MultiTimerIrqMux: acquire embedded RTOS mutex at +0x10c)
 * unit: hardware
 * @end */
void multi_timer_irq_mux_lock(MultiTimerIrqMux *self)
{
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)&self->mutex));
}

/* @k10d call_helper_on_struct_offset_0x10c_1043e814 @ 0x1043e814
 * name: verified (MultiTimerIrqMux: release embedded RTOS mutex at +0x10c)
 * unit: hardware
 * @end */
void multi_timer_irq_mux_unlock(MultiTimerIrqMux *self)
{
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)&self->mutex));
}
