/* @k10d invoke_virtual_slot_10_10371700 @ 0x10371700
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 032_sr_fl_capture_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_10_10371700(cls_10558104 *obj)
{
  vtbl_entry *vtbl = (vtbl_entry *)obj->field_0x20;
  vtbl[8].fn((int)&obj->field_0x20 + (int)vtbl[8].adj, 0);
}
