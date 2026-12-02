/* @k10d set_fields_and_call_virtual_slot @ 0x10372258
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 033_sr_menu_handler (unit names are model-proposed)
 * purpose:
 *   Sets two fields in a struct, calls a virtual method via vtable, then calls a helper
 *   function.
 * summary:
 *   The function writes the value 3 to offset 0x18 (param_1[6]) and 4 to offset 0x4c
 *   (param_1[0x13]) of the object pointed to by param_1. It then performs a virtual call
 *   using the vtable pointer at *param_1, specifically calling the method at vtable offset
 *   0x44 with a this-adjustment from the short at vtable offset 0x40. Finally, it calls
 *   init_object_with_offset_0x20 with the same object pointer. The caller is identified as
 *   virtual method slot 3 of class cls_10558104.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void set_fields_and_call_virtual_slot(cls_10558104 *obj)

{
  vtbl_entry *vt;

  obj->field_0x18 = 3;
  obj->field_0x4c = 4;
  vt = (vtbl_entry *)obj->field_0x0;
  vt[8].fn((int)vt[8].adj + (int)obj);
  init_object_with_offset_0x20((cls_10598538 *)obj);
  return;
}
