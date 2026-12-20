/* @k10d build_menu_item_list_103876dc @ 0x103876dc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Stores a parameter into an object field, updates two derived pointers, and triggers
 *   virtual notifications.
 * summary:
 *   Writes param_2 to offset 0x30 of the object in param_1. Calls menu_item_register to
 *   retrieve a related object, then calls gui_numeric_set_format with calculated offsets (0x34 and
 *   0x46 plus param_2*2) and constants 3 and 4. Invokes virtual method slot 1 on the
 *   related object three times after each update step.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_numeric.h"
#include "ui_screen_base.h"

void build_menu_item_list_103876dc(cls_10559448 *menu_obj,int item_count)

{
  int item_base;

  menu_obj->field_0x30 = item_count;
  item_base = menu_item_register((int)menu_obj,0x30c0059);
  gui_numeric_set_format((GuiNumeric *)(item_base),(uint16_t *)((uint8_t *)&menu_obj->field_0x34 + item_count * 2),(uint8_t)(3),(uint8_t)(0));
  (((vtbl_entry*)(*(int *)(item_base + 0xc)))[1].fn)(item_base + *(short *)(*(int *)(item_base + 0xc) + 8),1);
  item_base = menu_item_register((int)menu_obj,0x30c005a);
  (((vtbl_entry*)(*(int *)(item_base + 0xc)))[1].fn)(item_base + *(short *)(*(int *)(item_base + 0xc) + 8),1);
  item_base = menu_item_register((int)menu_obj,0x30c005b);
  gui_numeric_set_format((GuiNumeric *)(item_base),(uint16_t *)(&menu_obj->field_0x46 + item_count * 2),(uint8_t)(4),(uint8_t)(0));
  (((vtbl_entry*)(*(int *)(item_base + 0xc)))[1].fn)(item_base + *(short *)(*(int *)(item_base + 0xc) + 8),1);
  return;
}
