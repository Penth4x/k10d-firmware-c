/* @k10d register_nine_menu_items_103fd884 @ 0x103fd884
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 089_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Repeats a virtual call on an object derived from param_1, inserting one extra helper
 *   call before the final iteration.
 * summary:
 *   The function calls menu_item_register(*param_1) eight times to obtain an object
 *   pointer, then invokes virtual slot 2 (offset 0xc) on that object with a this-adjustment
 *   and argument 0. Before the seventh virtual call it also invokes
 *   gui_component_set_drawable_flag on the object with argument 0. The pattern is a
 *   fixed sequence of eight virtual dispatches with one auxiliary call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"
#include "ui_screen_base.h"

void register_nine_menu_items_103fd884(cls_10597dcc *_self_p1)

{
  int *param_1 = (int *)(void *)_self_p1;
  int iVar1;
  
  iVar1 = menu_item_register(*param_1,0x18e005e);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,0x18e005f);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,0x18e0060);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,0x18e0061);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,0x18e0062);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,0x18e0063);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,0x18e005b);
  gui_component_set_drawable_flag((GuiComponent *)(iVar1),(uint8_t)(0));
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,*(byte *)((int)param_1 + 0x22) + 0x18e0012);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  return;
}
