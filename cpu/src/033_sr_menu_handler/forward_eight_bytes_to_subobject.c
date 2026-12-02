/* @k10d forward_eight_bytes_to_subobject @ 0x10372340
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 033_sr_menu_handler (unit names are model-proposed)
 * purpose:
 *   Reads eight bytes from a struct and passes each to a distinct setter on a sub-object at
 *   offset 0x20.
 * summary:
 *   The function takes param_1, computes a sub-object pointer at param_1+0x20, and reads
 *   eight bytes from param_1 at offsets 0x64 through 0x6b. Each byte is passed as the
 *   second argument to a different callee (register_and_select_menu_item_10404afc through
 *   dispatch_mode_parameter_update_10405fc2), with the sub-object pointer as the first
 *   argument. The callees are unnamed, so the specific meaning of each byte is unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void forward_eight_bytes_to_subobject(cls_10558104 *mode_obj)

{
  int sub_obj;

  sub_obj = (int)&mode_obj->field_0x20;
  register_and_select_menu_item_10404afc(sub_obj, mode_obj->field_0x64);
  register_and_select_menu_item_10404bc8(sub_obj, mode_obj->field_0x65);
  register_and_select_menu_items_10404c94(sub_obj, mode_obj->field_0x66);
  dispatch_five_mode_variants(sub_obj, mode_obj->field_0x67);
  invoke_virtual_slot_on_two_objects_10405502(sub_obj, mode_obj->field_0x68);
  dispatch_seven_virtual_cases(sub_obj, mode_obj->field_0x69);
  dispatch_mode_parameter_update_10405aa8(sub_obj, mode_obj->field_0x6a);
  dispatch_mode_parameter_update_10405fc2(sub_obj, mode_obj->field_0x6b);
}
