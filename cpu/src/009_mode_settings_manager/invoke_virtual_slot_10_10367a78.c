/* @k10d invoke_virtual_slot_10_10367a78 @ 0x10367a78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 009_mode_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_10_10367a78(cls_105579a8 *obj)
{
  vtbl_entry *vtable = (vtbl_entry *)obj->field_0x18;
  vtable[8].fn((int)&obj->field_0x18 + vtable[8].adj, 0);
}
