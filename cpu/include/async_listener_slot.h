/* async_listener_slot.h - cls_1059e288 AsyncListenerSlot (typed consolidation)
 * Auto-generated from 6 .c files in cpu/src/103_settings_ui_context/ and
 * cpu/src/104_settings_context_manager/.
 * Do not edit manually.
 */

#ifndef __ASYNC_LISTENER_SLOT__
#define __ASYNC_LISTENER_SLOT__

#include "frv_intrinsics.h"
#include "structs.h"
#include "rtos_semaphore.h"
#include <stddef.h>
#include <stdint.h>

/* AsyncListenerSlot: 0x18 bytes */
typedef struct AsyncListenerSlot {
  void        *listener;    /* +0x00: registered listener object (vtable at *listener) */
  RtosSemaphore sem;         /* +0x04..+0x0b: RTOS semaphore */
  uint32_t     flag;        /* +0x0c: pending/busy flag */
  int32_t      last_result; /* +0x10: return value of last listener vslot[2] call */
  uint32_t     vtable;      /* +0x14: vtable pointer (DAT_1059e288) */
} AsyncListenerSlot;

_Static_assert(sizeof(cls_105a2bf8) == 0x08, "cls_105a2bf8 must be 0x08 bytes");
_Static_assert(sizeof(AsyncListenerSlot) == 0x18, "AsyncListenerSlot must be 0x18 bytes");
_Static_assert(offsetof(AsyncListenerSlot, listener) == 0x00, "listener at +0x00");
_Static_assert(offsetof(AsyncListenerSlot, sem) == 0x04, "sem at +0x04");
_Static_assert(offsetof(AsyncListenerSlot, flag) == 0x0c, "flag at +0x0c");
_Static_assert(offsetof(AsyncListenerSlot, last_result) == 0x10, "last_result at +0x10");
_Static_assert(offsetof(AsyncListenerSlot, vtable) == 0x14, "vtable at +0x14");

/* Prototypes */
AsyncListenerSlot * async_listener_slot_new(AsyncListenerSlot *self);
void async_listener_slot_delete(AsyncListenerSlot *self, uint flags);
bool async_listener_slot_attach(AsyncListenerSlot *self, void *listener);
uint32_t async_listener_slot_dispatch_and_release(AsyncListenerSlot *self, uint32_t event, uint32_t sub);
bool async_listener_slot_notify(AsyncListenerSlot *self, uint32_t event, uint32_t sub);
uint32_t async_listener_slot_detach(AsyncListenerSlot *self);

#endif /* __ASYNC_LISTENER_SLOT__ */
