/* @k10d cls_105b7498_delete @ 0x104ad1d6
 * name: verified (structural evidence: stores vtable 0x105b7498 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7498 (vtable 0x105b7498): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7498 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void usb_rx_ep_base_delete(cls_105b7498 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7498 *)0x0) {
    param_1->field_0x0 = 0x105b7498/*ROM*/;
    heap_free_2((cls_105c0074 *)param_1->field_0xc);
    param_1->field_0xc = 0;
    usb_ep_base_delete((uint32_t *)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
