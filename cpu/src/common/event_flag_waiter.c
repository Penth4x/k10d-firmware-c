/*
 * EventFlagWaiter (cls_1059e3b0, 0x14 bytes) — embedded RtosEventFlag wrapper.
 * Consolidated from cpu/src/105_memory_block_manager/ (2 functions).
 */
#include "event_flag_waiter.h"
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
/* @k10d cls_1059e3b0_new @ 0x1042794c
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x1059e3b0; returns param_1)
 * unit: common
 * purpose:
 *   Constructor of EventFlagWaiter (cls_1059e3b0, 0x14 bytes): allocates when
 *   NULL, installs vtable 0x1059e3b0, clears header words, constructs and
 *   creates embedded event flag at +0x08.
 * @end */
EventFlagWaiter *event_flag_waiter_new(EventFlagWaiter *self)
{
    if ((self != (EventFlagWaiter *)0) ||
        (self = (EventFlagWaiter *)heap_alloc((void *)sizeof(EventFlagWaiter)),
         self != (EventFlagWaiter *)0)) {
        self->vtable = (uint32_t)&DAT_1059e3b0/*ROM*/;
        self->field_0x0 = 0U;
        self->field_0x4 = 0U;
        rtos_event_flag_new((RtosEventFlag *)(void *)(&self->event_flag));
        rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&self->event_flag), 0U);
    }
    return self;
}

/* @k10d cls_1059e3b0_delete @ 0x1042799a
 * name: verified (structural evidence: stores vtable 0x1059e3b0 to +0x10; heap_free(this) under (param_2 & 1))
 * unit: common
 * purpose:
 *   Deleting destructor of EventFlagWaiter (cls_1059e3b0): resets vtable at
 *   +0x10, destroys embedded event flag at +0x08, and frees self when flags&1.
 * @end */
void event_flag_waiter_delete(EventFlagWaiter *self, uint32_t flags)
{
    if (self != (EventFlagWaiter *)0) {
        self->vtable = (uint32_t)&DAT_1059e3b0/*ROM*/;
        rtos_event_flag_delete((RtosEventFlag *)(void *)(&self->event_flag), 2U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
