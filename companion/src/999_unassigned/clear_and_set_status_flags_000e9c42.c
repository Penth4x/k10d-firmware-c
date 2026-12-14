/* @k10d clear_and_set_status_flags_000e9c42 @ 0x000e9c42
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Resets a global counter, clears bit 0 of a status word, and sets bits in two other
 *   global variables.
 * summary:
 *   The function writes 0 to DAT_00000420, clears the least significant bit of
 *   bRam00000000, calls wait_if_flag_is_two, then clears bit 0 of DAT_0000040a, sets bits 1
 *   and 2 of bRam00000000, sets bit 0 of DAT_00000400, and writes 0x10 to DAT_00000062. The
 *   specific roles of these globals are not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_and_set_status_flags_000e9c42(void)

{
  byte bVar1;
  
  IO8(0x420) = 0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0x7f;
  wait_if_flag_is_two();
  bVar1 = IO8(0x40a);
  IO8(0x40a) = bVar1 & 0xfe;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 4;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 2;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 1;
  IO8(0x62) = 0x10;
  return;
}
