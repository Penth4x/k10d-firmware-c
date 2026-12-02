/* @k10d invoke_virtual_slot_7_103733c8 @ 0x103733c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 034_menu_item_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_7_103733c8(cls_105584bc *obj)
{
  vtbl_entry *vtable = (vtbl_entry *)obj->field_0x464;
  vtable[7].fn((int)&obj->field_0x464 + vtable[7].adj, 0);
  return;
}
