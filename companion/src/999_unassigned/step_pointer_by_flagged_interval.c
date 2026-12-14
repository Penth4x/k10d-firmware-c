/* @k10d step_pointer_by_flagged_interval @ 0x000d0950
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates a global pointer by a flag-dependent step size, looping until a calculated
 *   limit is reached.
 * summary:
 *   The function selects a step size (0x9c4 or 0x823) and an offset (500 or 0x535) based on
 *   bits in DAT_0003f285 and DAT_0003c023. It iterates, adjusting the global pointer
 *   _DAT_0003ce70 and calling unsigned_divide or compute_modulo_000f7ca0 depending on the
 *   sign of the input parameter and the calculated difference between _DAT_000000d8 and
 *   _DAT_0003ce70. The loop terminates when the difference exceeds the parameter or a
 *   specific value (0x7ef4) is returned.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void step_pointer_by_flagged_interval(uint param_1)

{
  ushort uVar1;
  short sVar2;
  short sVar4;
  int iVar3;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = 0;
  if ((IO8(0x3f285) & 0x10) != 0) {
    if ((IO8(0x3c023) & 8) == 0) {
      iVar7 = 0x9c4;
      sVar2 = 500;
    }
    else {
      iVar7 = 0x823;
      sVar2 = 0x535;
    }
    do {
      uVar1 = IO16(0xd8);
      uVar5 = ((uint)uVar1 - (uint)IO16(0x3ce70)) + iVar6;
      if ((int)param_1 < 0) {
        sVar4 = compute_modulo_000f7ca0(IO16(0x3ce70),iVar7);
        IO16(0x3ce70) = sVar4 + sVar2;
        IO16(0x3ce72) = sVar2;
        return;
      }
      if ((int)uVar5 < 0) {
        iVar6 = IO16(0x3ce72) + 32000;
        uVar5 = uVar5 + iVar6;
        IO16(0x3ce72) = 0;
        param_1 = 0;
      }
      if (param_1 == 0) {
        iVar3 = unsigned_divide(uVar5,iVar7);
        param_1 = (iVar3 + 1) * iVar7;
        if (param_1 == 0x7ef4) {
          return;
        }
      }
    } while (uVar5 < param_1);
  }
  return;
}
