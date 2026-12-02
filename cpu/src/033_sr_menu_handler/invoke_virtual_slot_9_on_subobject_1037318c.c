/* @k10d invoke_virtual_slot_9_on_subobject_1037318c @ 0x1037318c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 033_sr_menu_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_9_on_subobject_1037318c(cls_105584bc *obj)
{
  // Virtual dispatch: invoke vtable slot 9 with this-adjusted receiver
  vtbl_entry *vtbl = (vtbl_entry *)obj->field_0x464;
  vtbl[9].fn((int)&obj->field_0x464 + (int)vtbl[9].adj);
}
