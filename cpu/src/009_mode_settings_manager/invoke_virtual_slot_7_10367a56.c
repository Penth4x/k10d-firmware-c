/* @k10d invoke_virtual_slot_7_10367a56 @ 0x10367a56
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 009_mode_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 7 of an object referenced at offset 0x18 of param_1 with a single
 *   argument of 0.
 * summary:
 *   The function performs a Cfront-style virtual call. It dereferences the pointer at
 *   param_1 + 0x18 to get the vtable, reads the function pointer at offset 0x3c (slot 7),
 *   and calls it. The 'this' pointer is adjusted by the short value at vtable offset 0x38.
 *   No other side effects or callees are present.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_7_10367a56(cls_105579a8 *obj)
{
  vtbl_entry *vtable = (vtbl_entry *)obj->field_0x18;
  /* Cfront-style vcall: this = &vtable_ptr_field + sign-extended 16-bit adj */
  int this_ptr = (int)&obj->field_0x18 + (int)vtable[7].adj;
  vtable[7].fn(this_ptr, 0);
}
