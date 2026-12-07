/* @k10d dispatch_mode_specific_handler_1040508a @ 0x1040508a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 090_sr_fl_menu (unit names are model-proposed)
 * purpose:
 *   Selects one of four indexed handlers based on param_2 and invokes a shared setup
 *   routine followed by a per-mode action.
 * summary:
 *   Maps param_2 values 0xc-0xf to indices 0-3, computes a pointer into a 7-byte-stride
 *   table, and calls format_string_to_buffer_10545140 with that pointer and params 3/4. For
 *   valid indices it calls menu_item_register(param_1) to obtain an object pointer, then
 *   passes it and the table pointer to glyph_draw. The specific camera subsystem is not
 *   identifiable from the provided callees or constants.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_mode_specific_handler_1040508a(int param_1,int param_2,void *param_3,void *param_4)

{
  int iVar1;
  void *pvVar2;
  uint uVar3;
  int iVar4;
  byte *pbVar5;
  bool bVar6;
  
  iVar4 = 4;
  if (param_2 == 0xc) {
    iVar4 = 0;
LAB_104050b6:
    bVar6 = SBORROW4(iVar4,4);
    iVar1 = iVar4 + -4;
LAB_104050b8:
    if (bVar6 == iVar1 < 0) {
      return;
    }
  }
  else {
    if (param_2 == 0xd) {
      iVar4 = 1;
      goto LAB_104050b6;
    }
    if (param_2 == 0xe) {
      iVar4 = 2;
      goto LAB_104050b6;
    }
    if (param_2 != 0xf) {
      bVar6 = false;
      iVar1 = 0;
      goto LAB_104050b8;
    }
    iVar4 = 3;
  }
  pbVar5 = (byte *)(iVar4 * 7 + -0x7ffe31ac);
  format_string_to_buffer_10545140(pbVar5,&DAT_10598608/*ROM*/,param_3,param_4);
  pvVar2 = (void *)0x0;
  if (iVar4 == 0) {
    uVar3 = 0x316002e;
  }
  else if (iVar4 == 1) {
    uVar3 = 0x316002f;
  }
  else if (iVar4 == 2) {
    uVar3 = 0x3160030;
  }
  else {
    if (iVar4 != 3) {
      bVar6 = true;
      goto LAB_10405118;
    }
    uVar3 = 0x3160031;
  }
  pvVar2 = (void *)menu_item_register(param_1,uVar3);
  bVar6 = pvVar2 == 0;
LAB_10405118:
  if (!bVar6) {
    glyph_draw(pvVar2,pbVar5);
  }
  return;
}
