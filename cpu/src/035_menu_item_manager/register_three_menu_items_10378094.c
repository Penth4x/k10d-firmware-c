/* @k10d register_three_menu_items_10378094 @ 0x10378094
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Computes three boolean flags from two input parameters and invokes a virtual method on
 *   an object to set each flag.
 * summary:
 *   The function derives three local variables (uVar2, uStack_c, uVar3) based on the
 *   zero/non-zero state of param_3 and param_4. It repeatedly calls menu_item_register with
 *   param_1 to obtain an object pointer, then performs a virtual call (slot 2) on that
 *   object, passing the object (with this-adjustment) and one of the computed flags as
 *   arguments. The specific role of the flags and the object is not determinable from the
 *   provided pseudocode and unknown callee.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void register_three_menu_items_10378094(cls_105586cc *param_1,uint32_t param_2,int param_3,int param_4)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uStack_c;
  
  uVar2 = 0;
  uStack_c = 0;
  uVar3 = 0;
  if (param_3 == 0) {
    if (param_4 == 0) {
      uStack_c = 1;
    }
    else {
      uVar2 = 1;
    }
  }
  else if (param_4 == 0) {
    uVar3 = 1;
  }
  else {
    uVar2 = 1;
  }
  iVar1 = menu_item_register((int)param_1,param_2 + 0x3000032);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),uVar2);
  iVar1 = menu_item_register((int)param_1,param_2 + 0x3000036);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),uStack_c)
  ;
  iVar1 = menu_item_register((int)param_1,param_2 + 0x300003a);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),uVar3);
  return;
}
