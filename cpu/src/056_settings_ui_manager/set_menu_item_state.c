/* @k10d set_menu_item_state @ 0x103c3cec
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 056_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Stores a state code in the object and toggles a virtual method on a related object
 *   based on the code value.
 * summary:
 *   Writes param_2 to offset 0x18 of the object. If param_2 matches specific values
 *   (0x1090017, 0x109001d, 0x1090022, 0x1090027), it calls a virtual method (slot 2) on an
 *   object obtained via menu_item_register with arguments 0 then 1. For other values
 *   (0x109002c, 0x1090031), it calls the same virtual method with arguments 1 then 0. The
 *   specific camera subsystem is not identifiable from the provided pseudocode and unknown
 *   callee.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void set_menu_item_state(cls_105951ec *param_1,int param_2)

{
  int iVar1;
  
  param_1->field_0x18 = param_2;
  if ((((param_2 == 0x1090017) || (param_2 == 0x109001d)) || (param_2 == 0x1090022)) ||
     (param_2 == 0x1090027)) {
    iVar1 = menu_item_register((int)param_1->field_0x0,0x109000b);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register((int)param_1->field_0x0,0x109000f);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  }
  else if ((param_2 == 0x109002c) || (param_2 == 0x1090031)) {
    iVar1 = menu_item_register((int)param_1->field_0x0,0x109000b);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    iVar1 = menu_item_register((int)param_1->field_0x0,0x109000f);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  }
  return;
}
