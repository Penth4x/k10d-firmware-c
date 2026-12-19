/* @k10d cls_1061e4c0_delete @ 0x105340e2
 * name: verified (structural evidence: stores vtable 0x1061e4c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e4c0 (vtable 0x1061e4c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e4c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_leaf.h"

void cls_1061e4c0_delete(cls_1061e4c0 *param_1,uint param_2)

{
  int iVar1;
  
  if (param_1 != (cls_1061e4c0 *)0x0) {
    param_1->field_0xc = (uintptr_t)(&DAT_1061e4c0);
    iVar1 = param_1->field_0x10;
    if (iVar1 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[6].fn)
                (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[6].adj + iVar1,3);
    }
    gui_leaf_delete((GuiLeaf *)(void *)(param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
