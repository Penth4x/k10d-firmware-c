/* @k10d init_object_and_call_virtual_slot_1037221e @ 0x1037221e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 033_sr_menu_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_register_writer_ops.h"

void init_object_and_call_virtual_slot_1037221e(cls_10558104 *obj)

{
  vtbl_entry *vtbl;

  obj->field_0x18 = 2;
  *(uint32_t *)&obj->field_0x54 = 0;
  obj->field_0x4c = 3;
  vtbl = (vtbl_entry *)obj->field_0x0;
  vtbl[8].fn((int)vtbl[8].adj + (int)obj);
  init_object_with_offset_0x20((cls_10598538 *)obj);
  return;
}
