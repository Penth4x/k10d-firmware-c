/* @k10d invoke_virtual_slot_8_on_five_members @ 0x10363a96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 002_settings_context (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_8_on_five_members(cls_105575b0 *obj)
{
    vtbl_entry *vtbl;
    int this_ptr;

    vtbl = (vtbl_entry *)obj->field_0x74;
    this_ptr = (int)&obj->field_0x74 + (int)vtbl[8].adj;
    vtbl[8].fn(this_ptr, 0);

    vtbl = (vtbl_entry *)obj->field_0xd8;
    this_ptr = (int)&obj->field_0xd8 + (int)vtbl[8].adj;
    vtbl[8].fn(this_ptr, 0);

    vtbl = (vtbl_entry *)obj->field_0x144;
    this_ptr = (int)&obj->field_0x144 + (int)vtbl[8].adj;
    vtbl[8].fn(this_ptr, 0);

    vtbl = (vtbl_entry *)obj->field_0x1b4;
    this_ptr = (int)&obj->field_0x1b4 + (int)vtbl[8].adj;
    vtbl[8].fn(this_ptr, 0);

    vtbl = (vtbl_entry *)obj->field_0x1dc;
    this_ptr = (int)&obj->field_0x1dc + (int)vtbl[8].adj;
    vtbl[8].fn(this_ptr, 0);
}
