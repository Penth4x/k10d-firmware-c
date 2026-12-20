/* @k10d dispatch_virtual_call_on_object_1038e19e @ 0x1038e19e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Resolves an object via a helper and invokes a virtual method on it with a single
 *   parameter.
 * summary:
 *   Calls menu_item_register with param_1 to obtain an object pointer. Uses the Cfront
 *   virtual call idiom to invoke virtual slot 2 (offset 0xc) of the object's vtable,
 *   passing the this-adjusted object pointer and param_2. The specific subsystem is not
 *   identifiable from the available information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_virtual_call_on_object_1038e19e(int item_id, uint32_t active_flag)

{
    int obj;
    int vtable;

    obj = menu_item_register(item_id,0x313000e);
    vtable = *(int *)(obj + 0xc);
    ((vtbl_entry *)vtable)[1].fn(obj + *(short *)(vtable + 8), active_flag);
    return;
}
