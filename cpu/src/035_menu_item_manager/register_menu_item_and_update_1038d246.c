/* @k10d register_menu_item_and_update_1038d246 @ 0x1038d246
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Copies 16 bytes from param_3 to a fixed global buffer, then calls a virtual method on
 *   an object retrieved via param_1.
 * summary:
 *   The function first performs a backward loop to copy 16 bytes (4 words) from the source
 *   buffer pointed to by param_3 into a fixed memory location at 0x00009800 (calculated as
 *   0x10 - 0x7ffe6808). It then calls menu_item_register with param_1 to obtain an object
 *   pointer. Depending on param_2, it either calls gui_box_set_fill_color or
 *   skips it, and finally invokes a virtual function (slot 1) on the object with an
 *   argument of 0 or 1. The specific subsystem is not identifiable from the provided
 *   callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_box.h"
#include "ui_screen_base.h"

void register_menu_item_and_update_1038d246(cls_10559dac *param_1,int param_2,void *param_3)

{
  uint32_t *puVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0x10;
  do {
    iVar2 = iVar3 + -4;
    *(uint32_t *)(iVar3 + -0x7ffe6808) = *(uint32_t *)(iVar2 + (int)param_3);
    iVar3 = iVar2;
  } while (iVar2 != 0);
  puVar1 = (uint32_t *)menu_item_register((int)param_1,0x3120001);
  if (param_2 == 0) {
    (((vtbl_entry*)(puVar1[3]))[1].fn)((int)*(short *)(puVar1[3] + 8) + (int)puVar1,0);
  }
  else {
    gui_box_set_fill_color((GuiBox *)(void *)(puVar1),0x800197fc);
    (((vtbl_entry*)(puVar1[3]))[1].fn)((int)*(short *)(puVar1[3] + 8) + (int)puVar1,1);
  }
  return;
}
