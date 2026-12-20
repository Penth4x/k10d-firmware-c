/* @k10d register_menu_item_with_data_1038f248 @ 0x1038f248
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Copies 16 bytes from param_3 to a fixed global location and notifies an object via
 *   virtual call.
 * summary:
 *   Retrieves an object pointer via menu_item_register. If param_2 is zero, it invokes
 *   virtual slot 1 on the object with argument 0. Otherwise, it copies 16 bytes (4 words)
 *   from param_3 to the global address 0x10491810 (calculated as 0x10 - 0x7ffe67dc), calls
 *   gui_box_set_fill_color on the object, and then invokes virtual slot 1 with
 *   argument 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_box.h"
#include "ui_screen_base.h"

void register_menu_item_with_data_1038f248(cls_1055a164 *param_1,int param_2,void *param_3)

{
  uint32_t *puVar1;
  int iVar2;
  int iVar3;
  
  puVar1 = (uint32_t *)menu_item_register((int)param_1,0x3150002);
  if (param_2 == 0) {
    (((vtbl_entry*)(puVar1[3]))[1].fn)((int)*(short *)(puVar1[3] + 8) + (int)puVar1,0);
  }
  else {
    iVar3 = 0x10;
    do {
      iVar2 = iVar3 + -4;
      *(uint32_t *)(iVar3 + -0x7ffe67dc) = *(uint32_t *)(iVar2 + (int)param_3);
      iVar3 = iVar2;
    } while (iVar2 != 0);
    gui_box_set_fill_color((GuiBox *)(void *)(puVar1),0x80019828);
    (((vtbl_entry*)(puVar1[3]))[1].fn)((int)*(short *)(puVar1[3] + 8) + (int)puVar1,1);
  }
  return;
}
