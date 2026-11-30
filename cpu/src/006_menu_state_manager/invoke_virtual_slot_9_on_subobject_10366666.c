/* @k10d invoke_virtual_slot_9_on_subobject_10366666 @ 0x10366666
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 006_menu_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_9_on_subobject_10366666(cls_105577f8 *obj)
{
    vtbl_entry *vtbl = (vtbl_entry *)obj->field_0x20;
    /* vtable this-adjustment: subobject base + signed 16-bit offset from entry[9] */
    int this_ptr = (int)&obj->field_0x20 + (int)vtbl[9].adj;
    vtbl[9].fn(this_ptr);
}
