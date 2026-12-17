/* @k10d invoke_virtual_slot_on_two_objects_103658cc @ 0x103658cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 004_settings_context (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_on_two_objects_103658cc(cls_105576e0 *obj)
{
  /* vtable slot 12 (offset 0x60): 16-bit this-adj + 32-bit fn */
  vtbl_entry *vt1 = (vtbl_entry *)obj->field_0x18;
  vtbl_entry *vt2 = (vtbl_entry *)obj->field_0x40;

  vt1[12].fn((int)&obj->field_0x18 + (int)vt1[12].adj);
  vt2[12].fn((int)&obj->field_0x40 + (int)vt2[12].adj);
}
