/* @k10d invoke_virtual_slot_12_10373414 @ 0x10373414
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 034_menu_item_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_12_10373414(cls_105584bc *obj)

{
  vtbl_entry *vtbl = (vtbl_entry *)obj->field_0x464;
  int adjusted_this = (int)&obj->field_0x464 + (int)vtbl[12].adj;
  vtbl[12].fn(adjusted_this);
}
