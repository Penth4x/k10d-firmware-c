/* @k10d split_value_and_write_parts @ 0x103bdbfc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 054_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Computes a value via a helper, splits it into high/low parts, and writes them to an
 *   object based on a flag.
 * summary:
 *   Calls build_event_payload_and_dispatch to compute a value in r4. Splits this value into
 *   high (div 10000) and low (mod 10000) shorts. If bit 1 of param_1[3] is set, it reads
 *   setting 0xab and calls a virtual method with arg 1. Otherwise, it uses
 *   menu_item_register to get an object and gui_numeric_set_format to write the high or low parts
 *   to it, bracketing the writes with virtual method calls (likely enable/disable or
 *   refresh).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"
#include "gui_numeric.h"
#include "ui_screen_base.h"

void split_value_and_write_parts(cls_10594e70 *_self_p1,uint8_t param_2,uint32_t param_3)

{
  int *param_1 = (int *)(void *)_self_p1;
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar_val;
  uint uVar4;
  uint32_t uVar5;
  uint auStack_24 [6];
  short auStack_c[2];
  
  auStack_c[0] = 0;
  auStack_c[1] = 0;
  uVar_val = build_event_payload_and_dispatch((int)param_1,param_2,param_3);
  auStack_c[0] = (short)(uVar_val / 10000);
  auStack_c[1] = (short)uVar_val + auStack_c[0] * -10000;
  if ((*(ushort *)(param_1 + 3) & 2) == 2) {
    auStack_24[0] = 0x1010084;
    auStack_24[1] = 0x1010085;
    auStack_24[2] = 0x1010086;
    auStack_24[3] = 0x1010087;
    auStack_24[4] = 0x1010088;
    auStack_24[5] = 0x1010089;
    uVar4 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1[2]),0xab);
    uVar2 = 0;
    uVar1 = 0;
    iVar3 = 1;
    do {
      if ((byte)((uint8_t *)0x10594e6a/*ROM*/)[uVar1] == uVar4) {
        uVar2 = uVar1 & 0xff;
      }
      if ((byte)((uint8_t *)0x10594e6b/*ROM*/)[uVar1] == uVar4) {
        uVar2 = uVar1 + 1 & 0xff;
      }
      if ((byte)((uint8_t *)0x10594e6c/*ROM*/)[uVar1] == uVar4) {
        uVar2 = uVar1 + 2 & 0xff;
      }
      iVar3 = iVar3 + -1;
      uVar1 = uVar1 + 3;
    } while (-1 < iVar3);
    iVar3 = menu_item_register(*param_1,auStack_24[uVar2]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
  }
  else if (auStack_c[0] == 0) {
    iVar3 = menu_item_register(*param_1,0x1010082);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    uVar5 = menu_item_register(*param_1,0x1010083);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&auStack_c[1]),(uint8_t)(4),(uint8_t)(1));
    iVar3 = menu_item_register(*param_1,0x1010083);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
  }
  else {
    uVar5 = menu_item_register(*param_1,0x1010082);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&auStack_c[0]),(uint8_t)(1),(uint8_t)(1));
    iVar3 = menu_item_register(*param_1,0x1010082);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    uVar5 = menu_item_register(*param_1,0x1010083);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&auStack_c[1]),(uint8_t)(4),(uint8_t)(0));
    iVar3 = menu_item_register(*param_1,0x1010083);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
  }
  return;
}
