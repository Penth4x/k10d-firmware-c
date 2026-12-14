/* @k10d update_status_flags_000e0010 @ 0x000e0010
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates several global flag bytes based on bit tests of other globals and returns a
 *   boolean status.
 * summary:
 *   The function clears bit 3 of DAT_0003c023 and then branches on bits of DAT_0003c127,
 *   DAT_0003c126, and DAT_0003c143. It modifies DAT_00000403 and DAT_00000503, calls
 *   call_d5678_with_0x14 and clear_and_set_flag_bits_000e00cc, and conditionally sets bit 5
 *   of DAT_0003c023 while returning 1. The specific roles of the DAT globals are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t update_status_flags_000e0010(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  IO8(0x3c023) = IO8(0x3c023) & 0xdf;
  if ((IO8(0x3c127) & 0x80) == 0) {
    if (((IO8(0x3c126) & 0x20) == 0) || ((IO8(0x3c143) & 0x40) == 0)) {
      bVar1 = IO8(0x403);
      IO8(0x403) = bVar1 & 0xef;
      bVar1 = IO8(0x403);
      IO8(0x403) = bVar1 & 0x7f;
      bVar1 = IO8(0x503);
      IO8(0x503) = bVar1 | 0x10;
      bVar1 = IO8(0x503);
      IO8(0x503) = bVar1 | 0x80;
      call_d5678_with_0x14();
      bVar1 = IO8(0x3);
      if ((-((int)((uint)bVar1 << 0x1b) >> 0x1f) != -((int)((uint)IO8(0x3c129) << 0x1e) >> 0x1f)) ||
         (bVar1 = IO8(0x3), (uint)(bVar1 >> 7) != -((int)((uint)IO8(0x3c129) << 0x1d) >> 0x1f)))
      {
        IO8(0x3c023) = IO8(0x3c023) | 0x20;
        uVar2 = 1;
      }
      clear_and_set_flag_bits_000e00cc();
    }
    else {
      bVar1 = IO8(0x403);
      IO8(0x403) = bVar1 & 0xef;
      bVar1 = IO8(0x403);
      IO8(0x403) = bVar1 & 0x7f;
      bVar1 = IO8(0x503);
      IO8(0x503) = bVar1 | 0x10;
      bVar1 = IO8(0x503);
      IO8(0x503) = bVar1 | 0x80;
      call_d5678_with_0x14();
      bVar1 = IO8(0x3);
      if (((bVar1 & 0x10) == 0) ||
         (bVar1 = IO8(0x3), (uint)(bVar1 >> 7) != -((int)((uint)IO8(0x3c129) << 0x1d) >> 0x1f)))
      {
        IO8(0x3c023) = IO8(0x3c023) | 0x20;
        uVar2 = 1;
      }
      bVar1 = IO8(0x3);
      IO8(0x3) = bVar1 & 0x7f;
      bVar1 = IO8(0x403);
      IO8(0x403) = bVar1 | 0x80;
      bVar1 = IO8(0x503);
      IO8(0x503) = bVar1 & 0x7f;
    }
  }
  else {
    bVar1 = IO8(0x3);
    if (((bVar1 & 0x10) == 0) || (bVar1 = IO8(0x3), (bVar1 & 0x80) == 0)) {
      IO8(0x3c023) = IO8(0x3c023) | 0x20;
      uVar2 = 1;
    }
  }
  return uVar2;
}
