/* @k10d invoke_virtual_slot_10_103733ee @ 0x103733ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 034_menu_item_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_10_103733ee(cls_105584bc *obj)
{
  vtbl_entry *vtbl = (vtbl_entry *)obj->field_0x464;
  vtbl[8].fn((int)&obj->field_0x464 + (int)vtbl[8].adj, 0);
}
