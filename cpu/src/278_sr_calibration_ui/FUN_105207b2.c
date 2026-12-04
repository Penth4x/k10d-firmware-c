/* @k10d FUN_105207b2 @ 0x105207b2
 * unit: 278_sr_calibration_ui (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t FUN_105207b2(int *param_1,uint32_t param_2,int param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  if (param_3 < (int)(uint)*(byte *)((int)param_1 + 5)) {
    uVar1 = (uint)*(byte *)(param_1 + 1) + param_3 & 0xff;
    if (((param_4 != 0) && (*(char *)(param_1 + 2) != '\0')) &&
       (uVar2 = 0, *(char *)(param_1 + 2) != '\0')) {
      do {
        if (*(ushort *)(param_1[3] + uVar2 * 2) == param_4) {
          uVar1 = uVar2 * *(byte *)((int)param_1 + 5) + uVar1 & 0xff;
          break;
        }
        uVar2 = uVar2 + 1 & 0xff;
      } while (uVar2 < *(byte *)(param_1 + 2));
    }
    *(uint32_t *)(uVar1 * 4 + *param_1) = param_2;
    uVar3 = 1;
    *(char *)(param_1 + 4) = *(char *)(param_1 + 4) + *(char *)(*(int *)(uVar1 * 4 + *param_1) + 4);
  }
  return uVar3;
}
