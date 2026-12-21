/* @k10d cls_105bce58_delete @ 0x104e0792
 * name: verified (structural evidence: stores vtable 0x105bce58 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bce58 (vtable 0x105bce58): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bce58 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_fsm_base.h"

void cls_105bce58_delete(cls_105bce58 *param_1,uint param_2)

{
  if (param_1 != (cls_105bce58 *)0x0) {
    param_1->field_0x8 = 0x105bce58/*ROM*/;
    usb_fsm_base_delete((UsbFsmBase *)(uintptr_t)((int)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
