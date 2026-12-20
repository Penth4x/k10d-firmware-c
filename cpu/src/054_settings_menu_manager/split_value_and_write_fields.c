/* @k10d split_value_and_write_fields @ 0x103c0c3e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 054_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper to compute a value, splits it into high/low parts, and conditionally
 *   writes them to an object via virtual calls.
 * summary:
 *   The function calls build_and_send_status_packet_103c0b8c with the input parameters,
 *   capturing the return value in r4. It decomposes this value into a high part (divided by
 *   10000) and a low part (remainder). If bit 1 of the third word in the object is set, it
 *   reads setting 0xab and calls a virtual method with argument 1. Otherwise, if the high
 *   part is zero, it calls a virtual method with 0, writes the low part via
 *   gui_numeric_set_format, and calls the virtual method with 1. If the high part is non-zero, it
 *   writes the high part, calls the virtual method with 1, writes the low part, and calls
 *   the virtual method with 1 again. The virtual calls appear to update fields in an object
 *   retrieved via menu_item_register.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"
#include "gui_numeric.h"
#include "ui_screen_base.h"

void split_value_and_write_fields(cls_10594f8c *_self_p1,uint32_t param_2,uint32_t param_3,int param_4)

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
  uVar_val = build_and_send_status_packet_103c0b8c((int)param_1,param_2,param_3,param_4);
  auStack_c[0] = (short)(uVar_val / 10000);
  auStack_c[1] = (short)uVar_val + auStack_c[0] * -10000;
  if ((*(ushort *)(param_1 + 3) & 2) == 2) {
    auStack_24[0] = 0x102004d;
    auStack_24[1] = 0x102004e;
    auStack_24[2] = 0x102004f;
    auStack_24[3] = 0x1020050;
    auStack_24[4] = 0x1020051;
    auStack_24[5] = 0x1020052;
    uVar4 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1[2]),0xab);
    uVar2 = 0;
    uVar1 = 0;
    iVar3 = 1;
    do {
      if ((byte)((uint8_t *)0x10594f83/*ROM*/)[uVar1] == uVar4) {
        uVar2 = uVar1 & 0xff;
      }
      if ((byte)((uint8_t *)0x10594f84/*ROM*/)[uVar1] == uVar4) {
        uVar2 = uVar1 + 1 & 0xff;
      }
      if ((byte)((uint8_t *)0x10594f85/*ROM*/)[uVar1] == uVar4) {
        uVar2 = uVar1 + 2 & 0xff;
      }
      iVar3 = iVar3 + -1;
      uVar1 = uVar1 + 3;
    } while (-1 < iVar3);
    iVar3 = menu_item_register(*param_1,auStack_24[uVar2]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
  }
  else if (auStack_c[0] == 0) {
    iVar3 = menu_item_register(*param_1,0x102004b);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    uVar5 = menu_item_register(*param_1,0x102004c);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&auStack_c[1]),(uint8_t)(4),(uint8_t)(1));
    iVar3 = menu_item_register(*param_1,0x102004c);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
  }
  else {
    uVar5 = menu_item_register(*param_1,0x102004b);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&auStack_c[0]),(uint8_t)(1),(uint8_t)(1));
    iVar3 = menu_item_register(*param_1,0x102004b);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    uVar5 = menu_item_register(*param_1,0x102004c);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&auStack_c[1]),(uint8_t)(4),(uint8_t)(0));
    iVar3 = menu_item_register(*param_1,0x102004c);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
  }
  return;
}
