/* @k10d invoke_virtual_slot_on_five_members @ 0x10363628
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 002_settings_context (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_on_five_members(cls_105575b0 *obj)
{
    vtbl_entry *vtbl;

    vtbl = (vtbl_entry *)obj->field_0x74;
    vtbl[9].fn((int)&obj->field_0x74 + (int)vtbl[9].adj);

    vtbl = (vtbl_entry *)obj->field_0xd8;
    vtbl[9].fn((int)&obj->field_0xd8 + (int)vtbl[9].adj);

    vtbl = (vtbl_entry *)obj->field_0x144;
    vtbl[9].fn((int)&obj->field_0x144 + (int)vtbl[9].adj);

    vtbl = (vtbl_entry *)obj->field_0x1b4;
    vtbl[9].fn((int)&obj->field_0x1b4 + (int)vtbl[9].adj);

    vtbl = (vtbl_entry *)obj->field_0x1dc;
    vtbl[9].fn((int)&obj->field_0x1dc + (int)vtbl[9].adj);
}
