/* @k10d register_menu_item_entry_10375f24 @ 0x10375f24
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Copies 16 bytes from param_3 to a fixed offset in param_2, then calls two helpers on
 *   param_1 and sets a flag byte.
 * summary:
 *   The function performs a 4-iteration loop copying 16 bytes from the source pointed to by
 *   param_3 into a destination calculated as param_2 * 0x10 + 0x8011932c. It then calls
 *   menu_item_register(param_1) twice, passing the first result to
 *   gui_box_set_fill_color. Finally, it performs a virtual call on the object
 *   returned by the second menu_item_register call (slot 3, offset 0xc) with argument 1,
 *   and sets the byte at param_1 + 0x34 + param_2 to 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_box.h"
#include "ui_screen_base.h"

void register_menu_item_entry_10375f24(cls_10558568 *param_1,int param_2,int param_3)

{
  uint32_t *puVar1;
  int iVar2;
  
  iVar2 = 0x10;
  do {
    iVar2 = iVar2 + -4;
    *(uint32_t *)(iVar2 + param_2 * 0x10 + -0x7ffe6cd4) = *(uint32_t *)(iVar2 + param_3);
  } while (iVar2 != 0);
  puVar1 = (uint32_t *)menu_item_register((int)param_1,param_2 + 0x3020002);
  gui_box_set_fill_color((GuiBox *)(void *)(puVar1),(uint32_t)(param_2 * 0x10 + -0x7ffe6cd4));
  iVar2 = menu_item_register((int)param_1,param_2 + 0x3020012);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  ((uint8_t *)&param_1->field_0x34)[param_2] = 1;
  return;
}
