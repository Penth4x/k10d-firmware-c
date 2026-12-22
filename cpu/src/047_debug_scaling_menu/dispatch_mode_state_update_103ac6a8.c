/* @k10d dispatch_mode_state_update_103ac6a8 @ 0x103ac6a8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 047_debug_scaling_menu (unit names are model-proposed)
 * purpose:
 *   Switches on a mode byte at offset 0x48 to conditionally invoke virtual methods and a
 *   helper function.
 * summary:
 *   The function reads a byte from param_1+0x48 and uses a switch statement to determine a
 *   boolean flag. For most cases (6, 8, 10, 0xc, 0xe, 0x16, 0x1c, 0x1e), the flag is false.
 *   For case 0x18 and the default case, the flag is true. If the flag is false, it calls a
 *   virtual method (slot 2) with argument 1 twice and then calls
 *   call_helper_and_set_flag_104b7744 with arguments 0x90 and 1. It also checks a value
 *   from check_object_property_43 and calls the virtual method again if non-zero. The
 *   virtual calls use menu_item_register to retrieve an object pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label_widget.h"
#include "ui_screen_base.h"
#include "shooting_ctrl_ops_b.h"

void dispatch_mode_state_update_103ac6a8(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  
  iVar5 = (int)param_1 + 8;
  iVar1 = menu_item_register(iVar5,0x209000a);
  uVar3 = 0;
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  uVar4 = 0;
  switch(*(uint8_t *)((int)param_1 + 0x48)) {
  case 6:
    uVar4 = 0x209005c;
    uVar3 = 0x2090066;
    bVar6 = false;
    break;
  case 8:
    uVar4 = 0x209005a;
    uVar3 = 0x2090064;
    bVar6 = false;
    break;
  case 10:
    uVar4 = 0x2090059;
    uVar3 = 0x2090063;
    bVar6 = false;
    break;
  case 0xc:
    uVar4 = 0x209005f;
    uVar3 = 0x2090069;
    bVar6 = false;
    break;
  case 0xe:
    uVar4 = 0x209005b;
    uVar3 = 0x2090065;
    bVar6 = false;
    break;
  case 0x16:
    uVar4 = 0x2090060;
    uVar3 = 0x209006a;
    bVar6 = false;
    break;
  case 0x18:
    uVar4 = 0x2090061;
    uVar3 = 0x209006b;
  default:
    bVar6 = uVar4 == 0;
    break;
  case 0x1c:
    uVar4 = 0x209005e;
    uVar3 = 0x2090068;
    bVar6 = false;
    break;
  case 0x1e:
    uVar4 = 0x209005d;
    uVar3 = 0x2090067;
    bVar6 = false;
  }
  if (!bVar6) {
    iVar1 = menu_item_register(iVar5,uVar4);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    iVar1 = menu_item_register(iVar5,uVar3);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    uVar2 = menu_item_register(iVar5,uVar3);
    gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar2)),(uint16_t)(0x90),(uint16_t)(1));
  }
  uVar3 = check_object_property_43(*(int *)((int)param_1 + 0x28));
  if (uVar3 != 0) {
    iVar1 = menu_item_register(iVar5,0x2090062);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  }
  return;
}
