/* @k10d query_exposure_mode_state_103d9148 @ 0x103d9148
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 078_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Returns the current exposure mode or related camera state based on a mode ID parameter.
 * summary:
 *   The function dispatches on param_2 (values like 0x1800027, 0x1800034, 0x180005a) to
 *   determine which camera state to query. It calls get_setting_by_index to retrieve a
 *   state value and compares it against bytes in the 0x1059655c-0x10596569 range to select
 *   an index. It then returns a value from a local array of 0x18xxxxx constants, which
 *   likely represent exposure modes (P, Tv, Av, etc.) or related camera settings. The
 *   initial virtual calls appear to be cleanup or notification steps.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

uint32_t query_exposure_mode_state_103d9148(cls_1059656c *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint32_t uVar5;

  iVar1 = menu_item_register((int)param_1->field_0x0,0x180000b);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register((int)param_1->field_0x0,0x180000c);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  uVar2 = get_setting_by_index((int)param_1,0xb);
  if (param_2 == 0x1800027) {
    /* Stock 0x103d91b6..0x103d91dc (dropped by Ghidra): r14-0x50..-0x40 */
    uint32_t tbl[5];
    tbl[0] = 0x01800017;
    tbl[1] = 0x0180001a;
    tbl[2] = 0x0180001d;
    tbl[3] = 0x01800020;
    tbl[4] = 0x01800023;
    iVar1 = 0xff;
    if (bRam1059655c == uVar2) {
      iVar1 = 0;
    }
    if (bRam1059655d == uVar2) {
      iVar1 = 1;
    }
    if (bRam1059655e == uVar2) {
      iVar1 = 2;
    }
    if (bRam1059655f == uVar2) {
      iVar1 = 3;
    }
    if (bRam10596560 == uVar2) {
      iVar1 = 4;
    }
    return ((uint)iVar1 < 5) ? tbl[iVar1] : 0;
  }
  if (param_2 == 0x180005a) {
    uint32_t tbl[6];
    tbl[0] = 0x180004c;
    tbl[1] = 0x180004e;
    tbl[2] = 0x1800050;
    tbl[3] = 0x1800052;
    tbl[4] = 0x1800054;
    tbl[5] = 0x1800056;
    uVar3 = get_setting_by_index((int)param_1,0xc);
    uVar4 = 0xff;
    uVar2 = 0;
    iVar1 = 1;
    do {
      if (*(byte *)(uVar2 + 0x10596561/*ROM*/) == uVar3) {
        uVar4 = uVar2 & 0xff;
      }
      if (*(byte *)(uVar2 + 0x10596562/*ROM*/) == uVar3) {
        uVar4 = uVar2 + 1 & 0xff;
      }
      if (*(byte *)(uVar2 + 0x10596563/*ROM*/) == uVar3) {
        uVar4 = uVar2 + 2 & 0xff;
      }
      iVar1 = iVar1 + -1;
      uVar2 = uVar2 + 3;
    } while (-1 < iVar1);
    uVar5 = (uVar4 < 6) ? tbl[uVar4] : 0;
    empty_virtual_method(0);
    return uVar5;
  }
  if (param_2 == 0x1800034) {
    uint32_t tbl[3];
    tbl[0] = 0x180002f;
    tbl[1] = 0x180002d;
    tbl[2] = 0x180002b;
    uVar2 = get_setting_by_index((int)param_1,0xd);
    iVar1 = 0xff;
    if (bRam10596567 == uVar2) {
      iVar1 = 0;
    }
    if (bRam10596568 == uVar2) {
      iVar1 = 1;
    }
    if (bRam10596569 == uVar2) {
      iVar1 = 2;
    }
    return ((uint)iVar1 < 3) ? tbl[iVar1] : 0;
  }
  if (param_2 == 0x180003e) {
    uint32_t tbl[3];
    tbl[0] = 0x1800039;
    tbl[1] = 0x1800037;
    tbl[2] = 0x1800035;
    uVar2 = get_setting_by_index((int)param_1,0xe);
    iVar1 = 0xff;
    if (bRam10596567 == uVar2) {
      iVar1 = 0;
    }
    if (bRam10596568 == uVar2) {
      iVar1 = 1;
    }
    if (bRam10596569 == uVar2) {
      iVar1 = 2;
    }
    return ((uint)iVar1 < 3) ? tbl[iVar1] : 0;
  }
  if (param_2 != 0x1800048) {
    return 0x180000e;
  }
  {
    uint32_t tbl[3];
    tbl[0] = 0x1800043;
    tbl[1] = 0x1800041;
    tbl[2] = 0x180003f;
    uVar2 = get_setting_by_index((int)param_1,0xf);
    iVar1 = 0xff;
    if (bRam10596567 == uVar2) {
      iVar1 = 0;
    }
    if (bRam10596568 == uVar2) {
      iVar1 = 1;
    }
    if (bRam10596569 == uVar2) {
      iVar1 = 2;
    }
    return ((uint)iVar1 < 3) ? tbl[iVar1] : 0;
  }
}
