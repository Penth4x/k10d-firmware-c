/* @k10d build_menu_item_groups @ 0x10386270
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Stores a value at offset 0x30 of an object, updates two sub-structures via a helper,
 *   and triggers virtual notifications.
 * summary:
 *   The function writes param_2 to the object at param_1 + 0x30. It retrieves a sub-object
 *   via menu_item_register and calls gui_numeric_set_format twice with calculated offsets (0x34
 *   and 0x3c) and constants 3 and 4. Between these calls, it invokes virtual methods (slot
 *   1) on the sub-objects to signal changes or updates. The specific camera subsystem is
 *   not identifiable from the provided pseudocode and unknown callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_numeric.h"
#include "ui_screen_base.h"

void build_menu_item_groups(cls_105592e8 *menu_obj,int item_count)

{
  int sub_obj;

  menu_obj->field_0x30 = item_count;
  sub_obj = menu_item_register((int)menu_obj,0x30b002c);
  gui_numeric_set_format((GuiNumeric *)(sub_obj),(uint16_t *)((uint8_t *)&menu_obj->field_0x34 + item_count * 2),(uint8_t)(3),(uint8_t)(0));
  (((vtbl_entry*)(*(int *)(sub_obj + 0xc)))[1].fn)(sub_obj + *(short *)(*(int *)(sub_obj + 0xc) + 8),1);
  sub_obj = menu_item_register((int)menu_obj,0x30b002d);
  (((vtbl_entry*)(*(int *)(sub_obj + 0xc)))[1].fn)(sub_obj + *(short *)(*(int *)(sub_obj + 0xc) + 8),1);
  sub_obj = menu_item_register((int)menu_obj,0x30b002e);
  gui_numeric_set_format((GuiNumeric *)(sub_obj),(uint16_t *)((uint16_t *)&menu_obj->field_0x3c + item_count),(uint8_t)(4),(uint8_t)(0));
  (((vtbl_entry*)(*(int *)(sub_obj + 0xc)))[1].fn)(sub_obj + *(short *)(*(int *)(sub_obj + 0xc) + 8),1);
  return;
}
