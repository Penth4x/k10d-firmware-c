/* @k10d cls_105a7a9c_delete @ 0x10464798
 * name: verified (ROM-verified: cls_105a7a9c destructor, resets vtable, frees under param_2 & 1)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Deleting destructor of class cls_105a7a9c (Display/Control CPUCOM channel).
 *   Resets the vtable, destroys base members, and frees the object when (param_2 & 1).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105a7a9c_delete(cls_105a7a9c *param_1, uint param_2)

{
  if (param_1 != (cls_105a7a9c *)0x0) {
    param_1->field_0x0 = 0x105a7a9c/*ROM*/;
    param_1->field_0x4 = 0x105a7b2c/*ROM*/;
    cls_105a7bf0_delete(&param_1->base_105a7bf0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
