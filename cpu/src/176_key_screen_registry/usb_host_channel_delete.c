/* @k10d usb_host_channel_delete @ 0x10482b08
 * name: verified (structural evidence: stores vtable 0x105ab720 to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab720 (vtable 0x105ab720): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab720 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_driver.h"

void usb_host_channel_delete(cls_105ab720 *param_1, uint param_2)

{
  if (param_1 != (cls_105ab720 *)0x0) {
    param_1->field_0x0 = 0x105ab720/*ROM*/;
    param_1->field_0x4 = 0x105ab780/*ROM*/;
    param_1->field_0x8 = 0x105ab7b8/*ROM*/;
    cls_105a2af8_delete(((char *)param_1 + 0x20),2);
    cls_105a2be0_delete(((char *)param_1 + 0x18),2);
    reset_vtable_and_free_if_flagged_10428202(&param_1->base_1059e4b0,0);
    sdfs_iface_delete(&param_1->field_0x4,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
