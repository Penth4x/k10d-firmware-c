/* @k10d register_menu_item_and_copy_data @ 0x1038e1cc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 60 bytes)
 * unit: 035_menu_item_manager (address-natural: after dispatch_virtual_call_on_object_1038e19e 0x1038e19e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text.h"
#include "ui_screen_base.h"
void register_menu_item_and_copy_data(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  /* stock frame offsets 0x18..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_18;
    uint8_t auStack_14[8];
    uint8_t tail_[4];
  } frame_;
  int iVar3;
  
  piVar1 = (int *)menu_item_register(param_2,0x3130013);
  gui_text_get_metrics(frame_.auStack_14, (GuiTextComponent *)piVar1);
  iVar3 = 8;
  do {
    iVar2 = iVar3 + -4;
    *(uint32_t *)(iVar2 + param_1) = *(uint32_t *)((int)&frame_.uStack_18 + iVar3);
    iVar3 = iVar2;
  } while (iVar2 != 0);
  return;
}
