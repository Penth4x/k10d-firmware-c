/* @k10d fat_null_formatter_delete @ 0x10481dce
 * name: verified (structural evidence: stores vtable 0x105ab540 to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab540 (vtable 0x105ab540): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab540 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_formatter.h"

void fat_null_formatter_delete(cls_105ab540 *param_1,uint param_2)

{
  if (param_1 != (cls_105ab540 *)0x0) {
    param_1->field_0x30 = 0x105ab540/*ROM*/;
    fat_formatter_delete((FatFormatter *)(uintptr_t)((int)param_1), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
