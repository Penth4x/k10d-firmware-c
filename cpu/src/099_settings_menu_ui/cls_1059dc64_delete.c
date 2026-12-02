/* @k10d cls_1059dc64_delete @ 0x1042316c
 * name: verified (structural evidence: stores vtable 0x1059dc64 to *this; heap_free(this) under (param_2 & 1))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059dc64 (vtable 0x1059dc64): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059dc64 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_1059dc64_delete(cls_1059dc64 *param_1,uint param_2)

{
  int *piVar1;
  
  if (param_1 != (cls_1059dc64 *)0x0) {
    param_1->field_0x10 = (uintptr_t)((void *)0x1059dc64/*ROM*/);
    (*pcRam1059dc88)((int)&param_1->field_0x0 + (int)sRam1059dc84);
    piVar1 = (int *)((uintptr_t)(param_1->field_0x0));
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    reset_vtable_and_free_if_flagged_103c71c8(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
