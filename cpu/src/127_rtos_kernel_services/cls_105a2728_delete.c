/* @k10d cls_105a2728_delete @ 0x10453c06
 * name: verified (structural evidence: stores vtable 0x105a2728 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a2728 (vtable 0x105a2728): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a2728 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"

void cls_105a2728_delete(cls_105a2728 *param_1,uint param_2)

{
  if (param_1 != (cls_105a2728 *)0x0) {
    param_1->field_0x4 = 0x105a2728/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a2758/*ROM*/;
    free_heap_if_flag_set_10454526((int)(&param_1->field_0x4c),(uint)(2));
    free_heap_if_flag_set_10454526((int)(&param_1->field_0x30),(uint)(2));
    free_heap_if_flag_set_10454526((int)(&param_1->field_0x14),(uint)(2));
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
