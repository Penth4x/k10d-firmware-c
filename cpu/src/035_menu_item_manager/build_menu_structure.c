/* @k10d build_menu_structure @ 0x1038762a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Stores a parameter in an object field and invokes virtual methods on associated sub-
 *   objects.
 * summary:
 *   The function writes param_2 to offset 0x30 of the object pointed to by param_1. It
 *   retrieves a sub-object via menu_item_register, calls gui_numeric_set_format with calculated
 *   offsets, and performs virtual calls on the sub-object. It repeats this pattern for a
 *   second sub-object and finally calls two other functions on the main object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_numeric.h"
#include "ui_screen_base.h"

void build_menu_structure(cls_10559448 *menu_obj,int item_count)

{
  int sub_obj;

  menu_obj->field_0x30 = item_count;
  sub_obj = menu_item_register((int)menu_obj,0x30c0059);
  gui_numeric_set_format((GuiNumeric *)(sub_obj),(uint16_t *)((uint8_t *)&menu_obj->field_0x34 + item_count * 2),(uint8_t)(3),(uint8_t)(0));
  (((vtbl_entry*)(*(int *)(sub_obj + 0xc)))[1].fn)(sub_obj + *(short *)(*(int *)(sub_obj + 0xc) + 8),1);
  sub_obj = menu_item_register((int)menu_obj,0x30c005a);
  (((vtbl_entry*)(*(int *)(sub_obj + 0xc)))[1].fn)(sub_obj + *(short *)(*(int *)(sub_obj + 0xc) + 8),1);
  sub_obj = menu_item_register((int)menu_obj,0x30c005b);
  gui_numeric_set_format((GuiNumeric *)(sub_obj),(uint16_t *)(&menu_obj->field_0x46 + item_count * 2),(uint8_t)(4),(uint8_t)(0));
  (((vtbl_entry*)(*(int *)(sub_obj + 0xc)))[1].fn)(sub_obj + *(short *)(*(int *)(sub_obj + 0xc) + 8),1);
  setup_menu_item_with_split((int)(menu_obj));
  invoke_virtual_slot_twice_103879d6((int)(menu_obj));
  return;
}
