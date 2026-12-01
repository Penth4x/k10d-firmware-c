/* @k10d invoke_virtual_slot_12_103686f0 @ 0x103686f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 011_ae_bracketing_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_12_103686f0(cls_10557a18 *obj)

{
  vtbl_entry *vtbl = (vtbl_entry *)obj->field_0x6c;
  vtbl[12].fn((cls_10557a18 *)((int)&obj->field_0x6c + vtbl[12].adj));
  return;
}
