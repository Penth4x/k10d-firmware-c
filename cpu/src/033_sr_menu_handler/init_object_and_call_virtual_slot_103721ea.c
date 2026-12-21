/* @k10d init_object_and_call_virtual_slot_103721ea @ 0x103721ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 033_sr_menu_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_register_writer_ops.h"

void init_object_and_call_virtual_slot_103721ea(cls_10558104 *obj)

{
  obj->field_0x18 = 1;
  obj->field_0x4c = 2;
  ((vtbl_entry *)obj->field_0x0)[8].fn((int)((vtbl_entry *)obj->field_0x0)[8].adj + (int)obj);
  init_object_with_offset_0x20((cls_10598538 *)obj);
  return;
}
