/* @k10d initialize_unknown_state_flags @ 0x000e0e08
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a fixed set of small integer constants to several low-address global variables.
 * summary:
 *   The function unconditionally sets DAT_00000063, DAT_00000062, DAT_00000060,
 *   DAT_00000420, and DAT_00000067 to specific values. It conditionally sets _DAT_00000064
 *   to either 0x1f or 3 based on the lower two bits of DAT_00000484. No memory-mapped I/O,
 *   function calls, or complex logic are present, suggesting a simple state or
 *   configuration initialization routine.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_unknown_state_flags(void)

{
  byte bVar1;
  
  IO8(0x67) = 0;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x13;
  IO8(0x60) = 4;
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    IO16(0x64) = 0x1f;
  }
  else {
    IO16(0x64) = 3;
  }
  IO8(0x420) = 6;
  IO8(0x67) = 2;
  return;
}
