/* @k10d init_object_and_call_virtual_slot_10364b70 @ 0x10364b70
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Sets two fields in an object, invokes a virtual method via vtable, and calls a helper
 *   function.
 * summary:
 *   The function writes 0 to offset 0x204 and 2 to offset 0x208 of the object pointed to by
 *   param_1. It then performs a virtual call to slot 8 (offset 0x44) of the object's
 *   vtable, passing the object as the this pointer. Finally, it calls
 *   release_object_at_offset_0x70 with the object as an argument. The specific subsystem or
 *   role is not determinable from the provided pseudocode and callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_register_writer_ops.h"

void init_object_and_call_virtual_slot_10364b70(cls_105aae94 *obj)

{
  vtbl_entry *vtbl;

  /* state words at 0x204/0x208 lie beyond the recovered struct extent */
  *(uint32_t *)((int)obj + 0x204) = 0;
  *(uint32_t *)((int)obj + 0x208) = 2;

  vtbl = (vtbl_entry *)obj->field_0x0;
  vtbl[8].fn((int)vtbl[8].adj + (int)obj);

  release_object_at_offset_0x70(obj);
  return;
}
