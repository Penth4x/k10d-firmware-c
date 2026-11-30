/* @k10d reset_field_and_call_virtual_slot @ 0x10364b06
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Clears a 4-byte field at offset 0x204 and invokes a virtual method on an object pointer
 *   at offset 0x70.
 * summary:
 *   The function writes zero to the memory location at param_1 + 0x204. It then
 *   dereferences the pointer at param_1 + 0x70 to get an object, and calls virtual slot
 *   0xec/8 (slot 23) on that object with a this-adjustment from offset 0xe8 and an argument
 *   of 0. Finally, it calls release_object_at_offset_0x70 with param_1 as the argument. The
 *   specific camera subsystem role is not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void reset_field_and_call_virtual_slot(cls_105575b0 *obj)

{
  uint32_t vtable;
  uint32_t sub_obj;

  obj->field_0x204 = 0;
  sub_obj = obj->field_0x70;
  vtable = *(uint32_t *)sub_obj;
  ((vtbl_entry *)vtable)[29].fn(sub_obj + (int)((vtbl_entry *)vtable)[29].adj, 0);
  release_object_at_offset_0x70(obj);
  return;
}
