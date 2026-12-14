/* @k10d initialize_several_globals @ 0x000d5b8a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets a small group of global variables to fixed initial values.
 * summary:
 *   Writes the constant 2 to DAT_000000c7, 3 to DAT_0003c31a, 0 to DAT_000000c0, and 3 to
 *   DAT_00000423. It also modifies the upper bytes of the 32-bit value at DAT_000000c1 by
 *   setting them to 0x13b203 while preserving the low byte. No callees are invoked and no
 *   MMIO or memory-mapped I/O is performed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_several_globals(void)

{
  byte bVar1;
  
  IO8(0xc7) = 0;
  IO16(0xc4) = 3;
  bVar1 = IO8(0xc7);
  IO8(0xc7) = bVar1 | 2;
  IO8(0x3c31a) = IO8(0xc1);
  IO8(0xc0) = 0;
  IO8(0xc3) = 0xb2;
  IO8(0xc2) = 0x13;
  IO8(0x423) = 3;
  return;
}
