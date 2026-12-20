/* @k10d build_two_menu_lists @ 0x10384ce4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Stores a value into an object field, updates two sub-objects via a helper, and triggers
 *   virtual notifications.
 * summary:
 *   The function writes param_2 to offset 0x30 of the object in param_1. It retrieves a
 *   sub-object via menu_item_register, calls gui_numeric_set_format with calculated offsets (0x34
 *   and 0x54) and constants 3 and 4, and invokes virtual method slot 1 on the sub-object
 *   multiple times. The specific camera subsystem is not identifiable from the provided
 *   pseudocode and unknown callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_numeric.h"
#include "ui_screen_base.h"

void build_two_menu_lists(cls_105590b8 *menu_mgr, int entry_count)

{
  int sub_obj;

  menu_mgr->field_0x30 = entry_count;

  sub_obj = menu_item_register((int)menu_mgr,0x30d0098);
  gui_numeric_set_format((GuiNumeric *)sub_obj,
                  (uint16_t *)((uint8_t *)&menu_mgr->field_0x34 + entry_count * 2),
                  (uint8_t)3, (uint8_t)0);
  /* vtable slot 1 dispatch; this-adjustment is a sign-extended 16-bit offset */
  ((vtbl_entry *)(*(int *)(sub_obj + 0xc)))[1].fn(
      sub_obj + *(short *)(*(int *)(sub_obj + 0xc) + 8), 1);

  sub_obj = menu_item_register((int)menu_mgr,0x30d0099);
  ((vtbl_entry *)(*(int *)(sub_obj + 0xc)))[1].fn(
      sub_obj + *(short *)(*(int *)(sub_obj + 0xc) + 8), 1);

  sub_obj = menu_item_register((int)menu_mgr,0x30d009a);
  gui_numeric_set_format((GuiNumeric *)sub_obj,
                  (uint16_t *)((uint8_t *)&menu_mgr->field_0x54 + entry_count * 2),
                  (uint8_t)4, (uint8_t)0);
  ((vtbl_entry *)(*(int *)(sub_obj + 0xc)))[1].fn(
      sub_obj + *(short *)(*(int *)(sub_obj + 0xc) + 8), 1);
}
