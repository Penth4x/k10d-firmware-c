/* @k10d adjust_clamped_counters @ 0x000c180a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates several byte-sized counters by adding or subtracting param_2, applying clamping
 *   via clamp_value_to_range_000d9ac0 based on flag states.
 * summary:
 *   The function branches on bits in DAT_0003c58b and DAT_0003c4de to determine which
 *   globals to modify. It adjusts DAT_0003c568, DAT_0003c56a, DAT_0003c56b, DAT_0003c496,
 *   and DAT_0003c497 by adding or subtracting the low byte of param_2 (sign determined by
 *   param_1). When specific flags are set, it calls clamp_value_to_range_000d9ac0 to clamp
 *   the resulting values against limits stored in other globals (e.g., 0x1c, 0xa4,
 *   DAT_0003c576, DAT_0003c577).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void adjust_clamped_counters(int param_1,uint param_2)

{
  signed char cVar1;
  signed char cVar2;
  
  cVar2 = (signed char)param_2;
  if ((BITS8(0x3c58b).b0 == 0)) {
    if ((BITS8(0x3c4de).b1 == 0)) {
      if (param_1 == 0) {
        IO8(0x3c568) = IO8(0x3c568) - cVar2;
      }
      else {
        IO8(0x3c568) = IO8(0x3c568) + cVar2;
      }
    }
    else if (IO8(0x3c440) == '\x11') {
      if (param_1 == 0) {
        cVar2 = -cVar2;
      }
      IO8(0x3c496) = IO8(0x3c47d) + cVar2;
      IO8(0x3c496) = clamp_value_to_range_000d9ac0(IO8(0x3c496),0x1c,0xa4);
    }
    else if ((BITS8(0x3c4df).b3 == 0)) {
      if ((param_2 & 1) == 1) {
        cVar2 = (signed char)(param_2 >> 1) + '\x01';
      }
      else {
        cVar2 = (signed char)(param_2 >> 1);
      }
      cVar1 = (signed char)(param_2 >> 1);
      if (param_1 == 0) {
        cVar1 = -cVar1;
        cVar2 = -cVar2;
      }
      IO8(0x3c497) = IO8(0x3c480) + cVar2;
      IO8(0x3c496) = IO8(0x3c47d) + cVar1;
      IO8(0x3c497) = clamp_value_to_range_000d9ac0(IO8(0x3c497),IO8(0x3c576),IO8(0x3c577));
      IO8(0x3c496) = clamp_value_to_range_000d9ac0(IO8(0x3c496),0x1c,0xa4);
    }
    else {
      if (param_1 == 0) {
        cVar2 = -cVar2;
      }
      IO8(0x3c497) = IO8(0x3c480) + cVar2;
      IO8(0x3c497) = clamp_value_to_range_000d9ac0(IO8(0x3c497),IO8(0x3c576),IO8(0x3c577));
    }
  }
  else {
    if ((BITS8(0x3c4de).b1 != 0)) {
      if (IO8(0x3c440) == '\x11') {
        IO8(0x3c496) = IO8(0x3c47d);
      }
      else {
        IO8(0x3c496) = IO8(0x3c47d);
        IO8(0x3c497) = IO8(0x3c480);
      }
    }
    if (param_1 == 0) {
      IO8(0x3c56a) = IO8(0x3c56a) - cVar2;
      IO8(0x3c56b) = IO8(0x3c56b) - cVar2;
    }
    else {
      IO8(0x3c56a) = IO8(0x3c56a) + cVar2;
      IO8(0x3c56b) = IO8(0x3c56b) + cVar2;
    }
  }
  return;
}
