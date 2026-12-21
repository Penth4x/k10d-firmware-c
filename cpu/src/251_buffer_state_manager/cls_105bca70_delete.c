/* @k10d cls_105bca70_delete @ 0x104e05b4
 * name: verified (structural evidence: stores vtable 0x105bca70 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bca70 (vtable 0x105bca70): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bca70 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_event_handler_base.h"

void cls_105bca70_delete(uint32_t *param_1,uint param_2)

{
  if (param_1 != (uint32_t *)0x0) {
    *param_1 = 0x105bca70/*ROM*/;
    param_1[1] = 0x105bcab8/*ROM*/;
    param_1[2] = 0x105bca58/*ROM*/;
    param_1[1] = 0x105bca40/*ROM*/;
    usb_event_handler_base_delete((UsbEventHandlerBase *)(uintptr_t)(param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
