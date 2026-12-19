/* @k10d cls_105a8b34_delete @ 0x1046b524
 * name: verified (structural evidence: stores vtable 0x105a8b34 to *this; heap_free(this) under (param_2 & 1))
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a8b34 (vtable 0x105a8b34): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a8b34 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105a8b34_delete(cls_105a8b34 *param_1, uint param_2)

{
  uintptr_t sp;
  uint32_t *puVar1;
  uint32_t auStack_18[2];
  
  puVar1 = (uint32_t *)auStack_18;
  if (param_1 != (cls_105a8b34 *)0x0) {
    param_1->field_0x0 = 0x105a8b34/*ROM*/;
    param_1->field_0x4 = 0x105a8b74/*ROM*/;
    param_1->field_0x18 = 0x105a8b94/*ROM*/;
    cls_105a2af8_delete(((char *)param_1 + 0x1b4),2);
    cls_105a2be0_delete(((char *)param_1 + 0x1ac),2);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x114 + (uint32_t)param_1,0x2,0x4c,(void *)cls_105a6cfc_delete,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0xdc + (uint32_t)param_1,0x2,0x1c,(void *)cls_105a6d8c_delete,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0xbc + (uint32_t)param_1,0x2,0x10,(void *)cls_105a705c_delete,0);
    cls_105a8a1c_delete((cls_105a8a1c *)((char *)param_1 + 0x78), 2);
    cls_105a2c1c_delete(((char *)param_1 + 0x8),0);
    reset_vtable_and_free_if_owned_10428142(&param_1->base_1059e458,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
