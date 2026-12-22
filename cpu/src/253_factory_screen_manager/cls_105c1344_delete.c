/* @k10d cls_105c1344_delete @ 0x104e71d8
 * name: verified (structural evidence: stores vtable 0x105c1344 to *this; heap_free(this) under (param_2 & 1))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c1344 (vtable 0x105c1344): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c1344 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "shooting_mode_ctx_ops.h"

void cls_105c1344_delete(cls_105c1344 *param_1,uint param_2)

{
  if (param_1 != (cls_105c1344 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c1344/*ROM*/);
    rtos_mutex_delete((RtosMutex *)(void *)&param_1->field_0x34, 2);
    rtos_mutex_delete((RtosMutex *)(void *)&param_1->field_0x2c, 2);
    reset_vtable_and_free_if_owned_10426e76(&param_1->base_1059e100,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
