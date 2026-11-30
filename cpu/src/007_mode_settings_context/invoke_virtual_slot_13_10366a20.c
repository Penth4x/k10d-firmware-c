/* @k10d invoke_virtual_slot_13_10366a20 @ 0x10366a20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 007_mode_settings_context (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_13_10366a20(cls_105577f8 *obj)

{
  vtbl_entry *vtbl = (vtbl_entry *)obj->field_0x20;
  vtbl[12].fn((int)&obj->field_0x20 + (int)vtbl[12].adj);
}
