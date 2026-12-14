/* @k10d poll_flag_and_delay @ 0x000ebac6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Loops checking bit 2 of DAT_000000cf and DAT_00000057, clearing flags and calling a
 *   delay function.
 * summary:
 *   The function enters an infinite loop that first checks if bit 2 of DAT_000000cf is set.
 *   If so, it either clears bit 1 of DAT_00000002 or decrements _DAT_0003c1e0, then clears
 *   bit 2 of DAT_000000cf. It then checks if bit 2 of DAT_00000057 is set or bit 7 of
 *   DAT_00000001 is clear to break the loop. If specific conditions on DAT_0003c396,
 *   DAT_0003f3e1, and DAT_0000004f are met, it clears bit 2 of DAT_0000004f and calls
 *   update_status_flags_and_counters_000de274 with argument 1000. Finally, it clears
 *   DAT_00000056 and bit 2 of DAT_00000057.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void poll_flag_and_delay(void)

{
  byte bVar1;
  
  while( true ) {
    bVar1 = IO8(0xcf);
    if ((bVar1 & 4) != 0) {
      if ((IO16(0x3c1e0) == 0) && ((IO8(0x3c4de) & 1) == 0)) {
        bVar1 = IO8(0x2);
        IO8(0x2) = bVar1 & 0xfd;
      }
      else {
        IO16(0x3c1e0) = IO16(0x3c1e0) + -1;
      }
      bVar1 = IO8(0xcf);
      IO8(0xcf) = bVar1 & 0xfb;
    }
    bVar1 = IO8(0x57);
    if (((bVar1 & 4) != 0) || (bVar1 = IO8(0x1), (bVar1 & 0x80) == 0)) break;
    if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
       (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      update_status_flags_and_counters_000de274(1000);
    }
  }
  IO16(0x56) = 0;
  bVar1 = IO8(0x57);
  IO8(0x57) = bVar1 & 0xfb;
  return;
}
