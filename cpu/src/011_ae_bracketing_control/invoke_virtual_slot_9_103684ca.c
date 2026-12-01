/* @k10d invoke_virtual_slot_9_103684ca @ 0x103684ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 011_ae_bracketing_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_9_103684ca(cls_10557a18 *obj)

{
  vtbl_entry *vtbl = (vtbl_entry *)obj->field_0x6c;
  /* virtual dispatch: call vtable slot 9 with this-adjusted pointer */
  vtbl[9].fn((int)&obj->field_0x6c + (int)vtbl[9].adj);
}
