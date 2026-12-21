#ifndef K10D_EVENT_FLAG_WAITER_H
#define K10D_EVENT_FLAG_WAITER_H

#include <stddef.h>
#include <stdint.h>
#include "rtos_event_flag.h"

/*
 * EventFlagWaiter (cls_1059e3b0, 0x14 bytes) — embeds an RtosEventFlag
 * (cls_105a2af8) at +0x08 with two status/context words at +0x00..+0x04 and
 * vtable pointer at +0x10 (&DAT_1059e3b0).
 */
typedef struct EventFlagWaiter {
    uint32_t     field_0x0;  /* +0x00: cleared to 0 on init */
    uint32_t     field_0x4;  /* +0x04: cleared to 0 on init */
    RtosEventFlag event_flag; /* +0x08..+0x0f: embedded RtosEventFlag (8 B) */
    uint32_t     vtable;     /* +0x10: ROM vtable pointer (&DAT_1059e3b0) */
} EventFlagWaiter;

_Static_assert(sizeof(EventFlagWaiter) == 0x14, "EventFlagWaiter size");
_Static_assert(offsetof(EventFlagWaiter, event_flag) == 0x08, "EventFlagWaiter.event_flag");
_Static_assert(offsetof(EventFlagWaiter, vtable)     == 0x10, "EventFlagWaiter.vtable");

EventFlagWaiter *event_flag_waiter_new(EventFlagWaiter *self);
void             event_flag_waiter_delete(EventFlagWaiter *self, uint32_t flags);

#endif /* K10D_EVENT_FLAG_WAITER_H */
