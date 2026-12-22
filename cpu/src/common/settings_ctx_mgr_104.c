#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_ctx_mgr_104.h"
#include "rtos_semaphore.h"
#include "rtos_event_flag.h"

/* @k10d cls_1059e298_delete @ 0x10427386
 * name: verified (structural evidence: stores vtable 0x1059e298 to *this; heap_free(this) under (param_2 & 1))
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e298 (vtable 0x1059e298): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e298 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059e298_delete(cls_1059e298 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e298 *)0x0) {
    param_1->field_0x1c = 0x1059e298/*ROM*/;
    rtos_semaphore_delete((RtosSemaphore *)(void *)param_1, 2);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1059e298_new @ 0x10427338
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x1059e298; returns param_1)
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e298 (vtable 0x1059e298, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x1059e298; returns param_1
 * @end */

int cls_1059e298_new(cls_1059e298 *param_1)

{
  if ((param_1 != (cls_1059e298 *)0x0) ||
     (param_1 = (cls_1059e298 *)heap_alloc((void *)0x20), param_1 != (cls_1059e298 *)0x0)) {
    param_1->field_0x1c = 0x1059e298/*ROM*/;
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)param_1));
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
  }
  return (int)param_1;
}

/* @k10d cls_1059e2a8_delete @ 0x104274d6
 * name: verified (structural evidence: stores vtable 0x1059e2a8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e2a8 (vtable 0x1059e2a8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e2a8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059e2a8_delete(cls_1059e2a8 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2a8 *)0x0) {
    param_1->field_0x14 = 0x1059e2a8/*ROM*/;
    rtos_semaphore_delete((RtosSemaphore *)(void *)param_1, 2);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1059e2a8_new @ 0x10427492
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x1059e2a8; returns param_1)
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e2a8 (vtable 0x1059e2a8, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x1059e2a8; returns param_1
 * @end */

int cls_1059e2a8_new(cls_1059e2a8 *param_1)

{
  if ((param_1 != (cls_1059e2a8 *)0x0) ||
     (param_1 = (cls_1059e2a8 *)heap_alloc((void *)0x18), param_1 != (cls_1059e2a8 *)0x0)) {
    param_1->field_0x14 = 0x1059e2a8/*ROM*/;
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)param_1));
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
  }
  return (int)param_1;
}

/* @k10d release_sem_and_clear_obj @ 0x1042743c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Releases a semaphore object and clears associated object pointers if present.
 * summary:
 *   Checks if the object at offset 8 (param_1[2]) is non-null. If so, it calls set_flg_obj
 *   on that object, stores the boolean result at offset 24 (param_1+6), clears the pointers
 *   at offsets 8, 12, and 16, and then calls sig_sem_obj on the main object. Returns the
 *   result of sig_sem_obj or 0 if the initial check failed.
 * @end */

uint32_t release_sem_and_clear_obj(uint32_t *param_1)

{
  uint32_t uVar1;
  bool bVar2;
  
  uVar1 = 0;
  if ((uint32_t *)param_1[2] != (uint32_t *)0x0) {
    bVar2 = rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)param_1[2]), *(uint32_t *)((int)param_1 + 0xc));
    *(bool *)(param_1 + 6) = bVar2;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    uVar1 = rtos_semaphore_signal((RtosSemaphore *)(void *)param_1);
  }
  return uVar1;
}

/* @k10d release_sem_and_set_flag @ 0x104273fa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Releases a semaphore object and sets a flag on an associated object if present.
 * summary:
 *   Checks if the third field of the input structure is non-null. If so, it calls
 *   set_flg_obj on that pointer, stores the boolean result in the seventh field, clears the
 *   third, fourth, and fifth fields, and calls sig_sem_obj on the input structure. Returns
 *   the result of sig_sem_obj or 0.
 * @end */

uint32_t release_sem_and_set_flag(uint32_t *param_1)

{
  uint32_t uVar1;
  bool bVar2;
  
  uVar1 = 0;
  if ((uint32_t *)param_1[2] != (uint32_t *)0x0) {
    bVar2 = rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)param_1[2]), *(uint32_t *)((int)param_1 + 0xc));
    *(bool *)(param_1 + 6) = bVar2;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    uVar1 = rtos_semaphore_signal((RtosSemaphore *)(void *)param_1);
  }
  return uVar1;
}

/* @k10d set_flag_and_wait_semaphore @ 0x1042750e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool set_flag_and_wait_semaphore(uint32_t *param_1,int param_2)

{
  if (param_2 != 0) {
    rtos_semaphore_wait_timed((RtosSemaphore *)(void *)param_1, _DAT_105a2bf0/*ROM*/);
    param_1[2] = param_2;
  }
  return param_2 != 0;
}

/* @k10d signal_semaphore_if_pending @ 0x1042753c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * @end */

uint32_t signal_semaphore_if_pending(uint32_t *param_1)

{
  uint32_t uVar1;
  uint8_t uVar2;
  
  uVar1 = 0;
  if (param_1[2] != 0) {
    uVar2 = rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)param_1[2]));
    *(uint8_t *)(param_1 + 4) = uVar2;
    param_1[2] = 0;
    uVar1 = rtos_semaphore_signal((RtosSemaphore *)(void *)param_1);
  }
  return uVar1;
}

/* @k10d store_three_values_if_valid @ 0x104273be
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Stores three parameters into a struct if two are non-zero, after calling twai_sem_obj.
 * summary:
 *   The function checks if param_2 and param_3 are non-zero. If so, it calls twai_sem_obj
 *   with the first argument and a global constant, then writes param_2, param_3, and
 *   param_4 to offsets 8, 12, and 16 of the struct pointed to by param_1. It returns 1 on
 *   success and 0 otherwise. The role of twai_sem_obj and the specific data being stored is
 *   not determinable from the provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t store_three_values_if_valid(uint32_t *param_1,int param_2,int param_3,uint32_t param_4)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_2 != 0) && (param_3 != 0)) {
    rtos_semaphore_wait_timed((RtosSemaphore *)(void *)param_1, _DAT_105a2bf0/*ROM*/);
    param_1[2] = param_2;
    param_1[3] = param_3;
    param_1[4] = param_4;
    uVar1 = 1;
  }
  return uVar1;
}
