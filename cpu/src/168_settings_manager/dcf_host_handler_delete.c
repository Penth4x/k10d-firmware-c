/* @k10d dcf_host_handler_delete @ 0x1047cb2a
 * name: verified (structural evidence: stores vtable 0x105aaa50 to *this; heap_free(this) under (param_2 & 1))
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aaa50 (vtable 0x105aaa50): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aaa50 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_req_handler.h"
#include "fat_drive_desc.h"

void dcf_host_handler_delete(cls_105aaa50 *param_1, uint param_2)

{
  if (param_1 != (cls_105aaa50 *)0x0) {
    param_1->field_0x0 = 0x105aaa50/*ROM*/;
    param_1->field_0x4 = 0x105aaac0/*ROM*/;
    param_1->field_0x18 = 0x105aab98/*ROM*/;
    destroy_and_maybe_free_object(((char *)param_1 + 0x4c),2);
    fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(((char *)param_1 + 0x44)), 2);
    free_heap_if_flagged_10482f3c(((char *)param_1 + 0x2c),2);
    cls_105a2b50_delete((cls_105a2b50 *)(void *)((char *)param_1 + 0x8),0);
    dcf_req_handler_delete((DcfReqHandler *)&param_1->base_105aacd8,0);
    reset_vtable_and_free_if_flagged_10428202(&param_1->base_1059e4b0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
