/* async_listener_slot.c - cls_1059e288 AsyncListenerSlot (typed consolidation)
 * Auto-generated from 6 .c files in cpu/src/103_settings_ui_context/ and
 * cpu/src/104_settings_context_manager/.
 * Do not edit manually.
 */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_semaphore.h"
#include "async_listener_slot.h"

/* @k10d cls_1059e288_new @ 0x104271f0
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x1059e288; returns param_1)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e288 (vtable 0x1059e288, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x1059e288; returns param_1
 * @end */

AsyncListenerSlot * async_listener_slot_new(AsyncListenerSlot *self)

{
  if ((self != (AsyncListenerSlot *)0x0) ||
     (self = (AsyncListenerSlot *)heap_alloc((void *)0x18), self != (AsyncListenerSlot *)0x0)) {
    self->vtable = (uint32_t)&DAT_1059e288/*ROM*/;
    self->listener = 0;
    rtos_semaphore_new((RtosSemaphore *)(void *)&self->sem);
    self->flag = 0;
    self->last_result = 0;
  }
  return self;
}

/* @k10d cls_1059e288_delete @ 0x10427236
 * name: verified (structural evidence: stores vtable 0x1059e288 to *this; heap_free(this) under (param_2 & 1))
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e288 (vtable 0x1059e288): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e288 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void async_listener_slot_delete(AsyncListenerSlot *self, uint flags)

{
  if (self != (AsyncListenerSlot *)0x0) {
    self->vtable = (uint32_t)&DAT_1059e288/*ROM*/;
    rtos_semaphore_delete((RtosSemaphore *)(void *)&self->sem, 2);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d set_pointer_and_clear_flag @ 0x10427270
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool async_listener_slot_attach(AsyncListenerSlot *self, void *listener)

{
  if (listener != 0) {
    rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem), _DAT_105a2bf0/*ROM*/);
    self->listener = listener;
    self->flag = 0;
  }
  return listener != 0;
}

/* @k10d invoke_listener_slot_two @ 0x104272a4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 of the object stored in the listener struct and signals a
 *   semaphore.
 * summary:
 *   The function dereferences the first pointer in the struct pointed to by param_1. If
 *   non-null, it calls virtual slot 2 (offset 0x14) of that object, passing the object
 *   pointer adjusted by the this-adjustment value at offset 0x10. The return value is
 *   stored at offset 16 of the struct, and the first and third fields are zeroed. Finally,
 *   it calls sig_sem_obj on the semaphore object at offset 4 of the struct.
 * @end */

/* event/sub: stock forwards r5/r6 untouched into the listener's slot 2 (validate_and_store_event_params
 * reads both); every caller loads an event code into r5 and a sub-id into r6 */
uint32_t async_listener_slot_dispatch_and_release(AsyncListenerSlot *self, uint32_t event, uint32_t sub)

{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  
  piVar1 = (int *)self->listener;
  uVar2 = 0;
  if (piVar1 != (int *)0x0) {
    iVar3 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1, event, sub);
    self->last_result = iVar3;
    self->listener = 0;
    self->flag = 0;
    uVar2 = rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem));
  }
  return uVar2;
}

/* @k10d invoke_virtual_slot_two_104272e4 @ 0x104272e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * @end */

bool async_listener_slot_notify(AsyncListenerSlot *self, uint32_t event, uint32_t sub)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)self->listener;
  if (piVar1 != (int *)0x0) {
    iVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1, event, sub);
    self->last_result = iVar2;
  }
  return piVar1 != (int *)0x0;
}

/* @k10d delete_signal_semaphore @ 0x10427312
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * @end */

uint32_t async_listener_slot_detach(AsyncListenerSlot *self)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (self->listener != 0) {
    self->listener = 0;
    self->flag = 0;
    uVar1 = rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem));
  }
  return uVar1;
}
