/* @k10d register_nine_menu_items_103fa390 @ 0x103fa390
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 089_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Repeatedly resolves an object via a helper and invokes its virtual slot 1 with argument
 *   0.
 * summary:
 *   The function calls menu_item_register on *param_1 eight times, each time performing a
 *   Cfront-style virtual call to slot 1 (offset 0xc) of the resolved object with a this-
 *   adjustment and argument 0. On the seventh iteration it also calls
 *   gui_component_set_drawable_flag with argument 0 before the virtual call. The
 *   repeated pattern suggests a sequence of state resets or notifications on a related
 *   object, but the specific subsystem is not identifiable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"
#include "ui_screen_base.h"

void register_nine_menu_items_103fa390(cls_10597d1c *_self_p1)

{
  int *param_1 = (int *)(void *)_self_p1;
  int iVar1;
  
  iVar1 = menu_item_register(*param_1,0x18f005e);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,0x18f005f);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,0x18f0060);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,0x18f0061);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,0x18f0062);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,0x18f0063);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,0x18f005b);
  gui_component_set_drawable_flag((GuiComponent *)(iVar1),(uint8_t)(0));
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(*param_1,*(byte *)((int)param_1 + 0x22) + 0x18f0012);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  return;
}
