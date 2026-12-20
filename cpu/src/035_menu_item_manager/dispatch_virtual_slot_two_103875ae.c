/* @k10d dispatch_virtual_slot_two_103875ae @ 0x103875ae
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves an object via a helper and invokes its virtual slot 2 with argument 1.
 * summary:
 *   The function calls menu_item_register with param_1 to obtain an object pointer. It then
 *   performs a virtual call to slot 2 (offset 0xc in the vtable) of that object, passing
 *   the adjusted object pointer and the constant 1. The initial check on a byte at param_1
 *   + 0x58 + param_2 is redundant as both branches execute identical code.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_virtual_slot_two_103875ae(cls_10559448 *menu_obj, int item_idx)
{
    int obj_ptr;
    int vtable_base;
    short this_adj;

    if (((uint8_t *)&menu_obj->field_0x58)[item_idx] == '\0') {
        obj_ptr = menu_item_register((int)menu_obj,0x30c0041 + (uint32_t)item_idx);
        vtable_base = *(int *)(obj_ptr + 0xc);
        this_adj = *(short *)(vtable_base + 8);
        ((vtbl_entry *)vtable_base)[1].fn(obj_ptr + this_adj, 1);
    }
    else {
        obj_ptr = menu_item_register((int)menu_obj,0x30c0014 + (uint32_t)item_idx);
        vtable_base = *(int *)(obj_ptr + 0xc);
        this_adj = *(short *)(vtable_base + 8);
        ((vtbl_entry *)vtable_base)[1].fn(obj_ptr + this_adj, 1);
    }
}
