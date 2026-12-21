/* @k10d FUN_104b0f6e @ 0x104b0f6e
 * unit: 214_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void usb_desc_mgr_select_speed(uint32_t *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  if (1 < *(byte *)((int)param_1 + 0x21)) {
    param_4 = 0;
  }
  iVar1 = (param_3 * 2 + param_4) * 4;
  **(uint32_t **)(param_2 + 8) = *(uint32_t *)(param_1[5] + iVar1);
  *(uint32_t *)(*(int *)(param_2 + 8) + 4) = *(uint32_t *)(param_1[4] + iVar1);
  *(uint32_t *)(*(int *)(param_2 + 8) + 8) = *param_1;
  *(uint32_t *)(*(int *)(param_2 + 8) + 0x14) = *(uint32_t *)(param_1[7] + iVar1);
  *(uint32_t *)(*(int *)(param_2 + 8) + 0x18) = *(uint32_t *)(param_1[6] + iVar1);
  return;
}
