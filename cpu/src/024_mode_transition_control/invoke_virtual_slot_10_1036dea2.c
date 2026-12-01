/* @k10d invoke_virtual_slot_10_1036dea2 @ 0x1036dea2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_10_1036dea2(cls_10557ecc *obj)
{
    vtbl_entry *vt = (vtbl_entry *)obj->field_0x18;
    /* vtable this-adjustment: base &obj->field_0x18 offset by signed 16-bit adj */
    int adjusted_this = (int)&obj->field_0x18 + (int)vt[8].adj;
    vt[8].fn(adjusted_this, 0);
}
