/* @k10d advance_state_machine_counter @ 0x000cca54
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Increments a state counter and shifts a related register based on a comparison with a
 *   threshold table.
 * summary:
 *   The function reads a 2-bit state from DAT_0003ce03 and compares it against a value from
 *   a table at DAT_0003f2cd. If the state is less than the threshold, it increments
 *   DAT_0003ce03 and left-shifts DAT_0003ce24 by 1. It returns 7 in several
 *   success/transition cases and 0 in one failure case. No external functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t advance_state_machine_counter(void)

{
  short sVar1;
  ushort uVar2;
  uint uVar3;
  undefined4 uVar4;
  
  uVar4 = 0;
  uVar3 = IO8(0x3ce03) & 3;
  if ((uVar3 != (IO8(0x3ce04) & 3)) || (uVar3 == 3)) {
    if (uVar3 == 3) {
      sVar1 = IO16(0x5a);
      if (sVar1 == 1) {
        IO8(0x3ce03) = IO8(0x3ce03) | 0x10;
        uVar4 = 7;
      }
      else if ((IO8(0x3ce08) & 4) != 0) {
        uVar4 = 7;
      }
    }
    else {
      if (uVar3 == 2) {
        if ((IO8(0x3ce08) & 4) != 0) {
          return 7;
        }
      }
      else if (uVar3 != 1) {
        return 0;
      }
      uVar2 = IO16(0x5a);
      if (uVar2 < (byte)(&DAT_0003f2cd)[uVar3]) {
        IO8(0x3ce03) = IO8(0x3ce03) + 1;
        IO16(0x3ce24) = IO16(0x3ce24) << 1;
        uVar4 = 7;
      }
    }
  }
  return uVar4;
}
