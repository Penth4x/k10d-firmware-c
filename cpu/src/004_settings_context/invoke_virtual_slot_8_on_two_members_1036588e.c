/* @k10d invoke_virtual_slot_8_on_two_members_1036588e @ 0x1036588e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 004_settings_context (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_8_on_two_members_1036588e(cls_105576e0 *obj)
{
  vtbl_entry *vtbl_a;
  vtbl_entry *vtbl_b;

  vtbl_a = (vtbl_entry *)obj->field_0x18;
  vtbl_a[8].fn((int)&obj->field_0x18 + (int)vtbl_a[8].adj, 0);
  vtbl_b = (vtbl_entry *)obj->field_0x40;
  vtbl_b[8].fn((int)&obj->field_0x40 + (int)vtbl_b[8].adj, 0);
}
