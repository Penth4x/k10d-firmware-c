/* @k10d copy_selected_8_byte_block @ 0x10408cc8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 154 bytes)
 * unit: 091_settings_menu_ui (address-natural: after invoke_virtual_method_on_object_10408c9a 0x10408c9a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text.h"
#include "ui_screen_base.h"
void copy_selected_8_byte_block(int param_1,int param_2,int param_3)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  int *piStack_18;
  uint8_t auStack_14 [8];
  int iVar6;
  
  piVar1 = (int *)menu_item_register(param_2,0x319000c);
  piStack_18 = (int *)menu_item_register(param_2,0x319000d);
  piVar2 = (int *)menu_item_register(param_2,0x319000e);
  piVar3 = (int *)menu_item_register(param_2,0x319000f);
  piVar4 = piVar1;
  if ((((param_3 != 0) && (piVar4 = piStack_18, param_3 != 1)) && (piVar4 = piVar2, param_3 != 2))
     && (piVar4 = piVar3, param_3 != 3)) {
    piVar4 = piVar1;
  }
  gui_text_get_metrics(auStack_14, (GuiTextComponent *)piVar4);
  iVar6 = 8;
  do {
    iVar5 = iVar6 + -4;
    *(uint32_t *)(iVar5 + param_1) = *(uint32_t *)(auStack_14 + iVar6 + -4);
    iVar6 = iVar5;
  } while (iVar5 != 0);
  return;
}
