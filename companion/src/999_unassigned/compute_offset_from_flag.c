/* @k10d compute_offset_from_flag @ 0x000d0924
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Selects a 16-bit offset based on a flag bit and stores the sum with a base value into a
 *   global.
 * summary:
 *   Reads a flag bit (bit 3) from DAT_0003c023 to choose between two adjacent 16-bit values
 *   at 0x0003f498 and 0x0003f49a. Adds the selected value to the 16-bit content of
 *   DAT_000000d8 and stores the result in DAT_0003ce70. Sets DAT_0003ce72 to zero. No
 *   callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void compute_offset_from_flag(void)

{
  short sVar1;
  short sVar2;
  
  sVar1 = IO16(0x3f498);
  if ((BITS8(0x3c023).b3 != 0)) {
    sVar1 = IO16(0x3f49a);
  }
  sVar2 = IO16(0xd8);
  IO16(0x3ce70) = sVar2 + sVar1;
  IO16(0x3ce72) = 0;
  return;
}
