/* @k10d cls_105a7db4_delete @ 0x104669e2
 * name: verified (structural evidence: stores vtable 0x105a7db4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7db4 (vtable 0x105a7db4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7db4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105a7db4_delete(cls_105a7db4 *param_1,uint param_2)

{
  if (param_1 != (cls_105a7db4 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105a7db4/*ROM*/;
    destroy_four_member_objects(param_1);
    cls_105a2be0_delete(&param_1->field_0x14,2);
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
