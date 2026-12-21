/* @k10d init_object_and_call_virtual_slot_10366ff0 @ 0x10366ff0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 008_mode_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_register_writer_ops.h"

void init_object_and_call_virtual_slot_10366ff0(cls_105577f8 *mode_obj)

{
  vtbl_entry *vtbl;

  mode_obj->field_0x1c = 0;
  mode_obj->field_0x4c = 1;
  vtbl = (vtbl_entry *)mode_obj->field_0x0;
  vtbl[8].fn((int)vtbl[8].adj + (int)mode_obj);
  init_object_with_offset_field_10366c8a((cls_10558c04 *)mode_obj);
  return;
}
