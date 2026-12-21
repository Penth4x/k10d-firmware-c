/* @k10d init_object_and_call_virtual_slot_10364ba6 @ 0x10364ba6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Sets two fields in an object, invokes a virtual method, and calls a helper function.
 * summary:
 *   The function writes 0 to offset 0x204 and 3 to offset 0x208 of the object pointed to by
 *   param_1. It then performs a virtual call through the vtable at offset 0x44, passing the
 *   object as the first argument. Finally, it calls release_object_at_offset_0x70 with the
 *   object pointer. The specific subsystem or camera role is not determinable from the
 *   provided pseudocode and callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_register_writer_ops.h"

void init_object_and_call_virtual_slot_10364ba6(cls_105575b0 *obj)

{
  ((int *)obj)[0x81] = 0;
  ((int *)obj)[0x82] = 3;
  {
    vtbl_entry *vt = (vtbl_entry *)*(int *)obj;
    vt[8].fn((int)vt[8].adj + (int)obj);
  }
  release_object_at_offset_0x70(obj);
  return;
}
