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

void cls_105a8b34_delete(uint32_t *param_1,uint param_2)

{
  uintptr_t sp;
  uint32_t *puVar1;
  uint8_t auStack_18 [8];
  
  puVar1 = (uint32_t *)auStack_18;
  if (param_1 != (uint32_t *)0x0) {
    *param_1 = 0x105a8b34/*ROM*/;
    param_1[1] = 0x105a8b74/*ROM*/;
    param_1[6] = 0x105a8b94/*ROM*/;
    cls_105a2af8_delete(param_1 + 0x6d,2);
    cls_105a2be0_delete(param_1 + 0x6b,2);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x114 + (uint32_t)param_1,0x2,0x4c,(void *)(__frv_reg_unset(7)),(int)param_1);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0xdc + (uint32_t)param_1,0x2,0x1c,(void *)(__frv_reg_unset(7)),(int)param_1);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0xbc + (uint32_t)param_1,0x2,0x10,(void *)(__frv_reg_unset(7)),(int)param_1);
    cls_105a8a1c_delete(param_1 + 0x1e,2);
    cls_105a2c1c_delete(param_1 + 2,0);
    reset_vtable_and_free_if_owned_10428142(param_1 + 1,0);
    reset_vtable_and_free_if_flagged_10428264(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
