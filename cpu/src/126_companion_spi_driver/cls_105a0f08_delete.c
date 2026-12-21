/* @k10d cls_105a0f08_delete @ 0x10443598
 * name: verified (structural evidence: stores vtable 0x105a0f08 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0f08 (vtable 0x105a0f08): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0f08 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "irq_driver_base.h"

void cls_105a0f08_delete(cls_105a0f08 *param_1,uint param_2)

{
  if (param_1 != (cls_105a0f08 *)0x0) {
    param_1->field_0x4 = 0x105a0f08/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a0f30/*ROM*/);
    rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x8))[2]), 2);
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
