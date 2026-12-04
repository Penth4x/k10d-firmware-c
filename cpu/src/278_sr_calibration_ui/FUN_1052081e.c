/* @k10d FUN_1052081e @ 0x1052081e
 * unit: 278_sr_calibration_ui (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t FUN_1052081e(int *param_1,uint param_2,uint param_3)

{
  uint32_t uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if ((int)param_2 < (int)((uint)*(byte *)((int)param_1 + 5) + (uint)*(byte *)(param_1 + 1))) {
    if ((((*(byte *)(param_1 + 1) == 0) || (param_2 != 0)) && (param_3 != 0)) &&
       ((*(char *)(param_1 + 2) != '\0' && (uVar2 = 0, *(char *)(param_1 + 2) != '\0')))) {
      do {
        if (*(ushort *)(param_1[3] + uVar2 * 2) == param_3) {
          param_2 = uVar2 * *(byte *)((int)param_1 + 5) + param_2 & 0xff;
          break;
        }
        uVar2 = uVar2 + 1 & 0xff;
      } while (uVar2 < *(byte *)(param_1 + 2));
    }
    uVar1 = *(uint32_t *)(*param_1 + param_2 * 4);
  }
  return uVar1;
}
