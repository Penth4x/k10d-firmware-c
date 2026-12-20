/* @k10d build_menu_item_list_10384c32 @ 0x10384c32
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Stores a parameter into an object field, updates two sub-structures via a helper, and
 *   triggers virtual calls.
 * summary:
 *   The function writes param_2 to offset 0x30 of the object in param_1. It retrieves a
 *   sub-object via menu_item_register and calls gui_numeric_set_format with calculated offsets
 *   (0x34 and 0x54) and constants 3 and 4. It performs virtual dispatches on the sub-object
 *   and finally calls two other functions with the original object pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_numeric.h"
#include "ui_screen_base.h"

void build_menu_item_list_10384c32(cls_105590b8 *menu_obj,int item_count)

{
  int reg_result;

  menu_obj->field_0x30 = item_count;
  reg_result = menu_item_register((int)menu_obj,0x30d0098);
  gui_numeric_set_format((GuiNumeric *)(reg_result),(uint16_t *)((uint8_t *)&menu_obj->field_0x34 + item_count * 2),(uint8_t)(3),(uint8_t)(0));
  (((vtbl_entry*)(*(int *)(reg_result + 0xc)))[1].fn)(reg_result + *(short *)(*(int *)(reg_result + 0xc) + 8),1);
  reg_result = menu_item_register((int)menu_obj,0x30d0099);
  (((vtbl_entry*)(*(int *)(reg_result + 0xc)))[1].fn)(reg_result + *(short *)(*(int *)(reg_result + 0xc) + 8),1);
  reg_result = menu_item_register((int)menu_obj,0x30d009a);
  gui_numeric_set_format((GuiNumeric *)(reg_result),(uint16_t *)((int)&menu_obj->field_0x54 + item_count * 2),(uint8_t)(4),(uint8_t)(0));
  (((vtbl_entry*)(*(int *)(reg_result + 0xc)))[1].fn)(reg_result + *(short *)(*(int *)(reg_result + 0xc) + 8),1);
  register_and_configure_menu_items((int)(menu_obj));
  invoke_virtual_slot_twice_10384fde((int)(menu_obj));
  return;
}
