/* @k10d set_state_and_init_subobject @ 0x10365032
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Sets a state field to 3 and initializes a sub-object at offset 0x1dc via three helper
 *   calls.
 * summary:
 *   Writes the constant 3 to the field at offset 0x204 of the object passed in param_1.
 *   Calls call_helper_on_struct_field_1036c46c with no arguments, then calls
 *   compute_and_store_pair_deltas and call_helper_on_struct_field_1036c41a using a pointer
 *   to offset 0x1dc of the object. The specific roles of the callees and the object are not
 *   determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void set_state_and_init_subobject(cls_10558a60 *obj)

{
  /* nested sub-object of the same class at offset 0x1dc */
  cls_10558a60 *sub_obj = (cls_10558a60 *)((int)obj + 0x1dc);

  /* state field at 0x204 — beyond cls_10558a60's current 0x69-byte extent */
  *(uint32_t *)((int)obj + 0x204) = 3;
  call_helper_on_struct_field_1036c46c();
  compute_and_store_pair_deltas(sub_obj);
  call_helper_on_struct_field_1036c41a(obj, sub_obj, 1);
  return;
}
