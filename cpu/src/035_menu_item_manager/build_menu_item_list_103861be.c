/* @k10d build_menu_item_list_103861be @ 0x103861be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Stores a parameter at offset 0x30 and invokes a sequence of virtual calls and helper
 *   functions on the object.
 * summary:
 *   The function writes param_2 to the object at offset 0x30. It then calls
 *   menu_item_register and gui_numeric_set_format with calculated offsets, followed by multiple
 *   virtual method invocations via the vtable pointer at offset 0xc. Finally, it calls
 *   register_menu_item_with_split_1038636e and invoke_virtual_slot_twice_1038656a. The
 *   specific subsystem is not identifiable from the provided pseudocode and unknown
 *   callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_numeric.h"
#include "ui_screen_base.h"

void build_menu_item_list_103861be(cls_105592e8 *obj,int value)

{
  int reg_ret;

  obj->field_0x30 = value;
  reg_ret = menu_item_register((int)obj,0x30b002c);
  gui_numeric_set_format((GuiNumeric *)(reg_ret),(uint16_t *)((uint8_t *)&obj->field_0x34 + value * 2),(uint8_t)(3),(uint8_t)(0));
  (((vtbl_entry*)(*(int *)(reg_ret + 0xc)))[1].fn)(reg_ret + *(short *)(*(int *)(reg_ret + 0xc) + 8),1);
  reg_ret = menu_item_register((int)obj,0x30b002d);
  (((vtbl_entry*)(*(int *)(reg_ret + 0xc)))[1].fn)(reg_ret + *(short *)(*(int *)(reg_ret + 0xc) + 8),1);
  reg_ret = menu_item_register((int)obj,0x30b002e);
  gui_numeric_set_format((GuiNumeric *)(reg_ret),(uint16_t *)((uint16_t *)&obj->field_0x3c + value),(uint8_t)(4),(uint8_t)(0));
  (((vtbl_entry*)(*(int *)(reg_ret + 0xc)))[1].fn)(reg_ret + *(short *)(*(int *)(reg_ret + 0xc) + 8),1);
  register_menu_item_with_split_1038636e((int)(obj));
  invoke_virtual_slot_twice_1038656a((int)(obj));
  return;
}
