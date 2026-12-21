/* @k10d cls_10594e70_delete @ 0x103bdeca
 * name: verified (structural evidence: stores vtable 0x10594e70 to *this; heap_free(this) under (param_2 & 1))
 * unit: 054_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10594e70 (vtable 0x10594e70): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10594e70 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "fat_drive_desc.h"

void cls_10594e70_delete(cls_10594e70 *param_1,uint param_2)

{
  int *piVar1;
  
  if (param_1 != (cls_10594e70 *)0x0) {
    param_1->field_0x10 = (uintptr_t)((void *)0x10594e70/*ROM*/);
    param_1->field_0x14 = 0x10594f00/*ROM*/;
    (*pcRam10594e94)((int)&param_1->field_0x0 + (int)sRam10594e90);
    piVar1 = (int *)((uintptr_t)(param_1->field_0x0));
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(&param_1->field_0x28), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    reset_vtable_and_free_if_flagged_103c71c8(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
