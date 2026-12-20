/* @k10d cpucom_ch_base_delete @ 0x1046513e
 * name: verified (structural evidence: stores vtable 0x105a7bf0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7bf0 (vtable 0x105a7bf0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7bf0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_ch_base_delete(cls_105a7bf0 *param_1, uint param_2)

{
  if (param_1 != (cls_105a7bf0 *)0x0) {
    param_1->field_0x0 = 0x105a7bf0/*ROM*/;
    param_1->field_0x4 = 0x105a7c80/*ROM*/;
    cls_105a2af8_delete(param_1->_sub_0x34,2);
    cls_1059e288_delete(&param_1->base_1059e288,2);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
