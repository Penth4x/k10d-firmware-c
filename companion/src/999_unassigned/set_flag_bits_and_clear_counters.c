/* @k10d set_flag_bits_and_clear_counters @ 0x000daea2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bit 0x67 in two flag words and zeroes two adjacent data words.
 * summary:
 *   The function performs four simple memory operations: it ORs 0x67 into bRam00000000 and
 *   DAT_00000400, then writes 0 to DAT_00000062 and DAT_00000420. No callees are invoked.
 *   The specific meaning of these globals is not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void set_flag_bits_and_clear_counters(void)

{
  byte bVar1;
  
  BITS8(0x0).b0 = 1;
  BITS8(0x0).b1 = 1;
  BITS8(0x0).b2 = 1;
  BITS8(0x0).b5 = 1;
  BITS8(0x0).b6 = 1;
  BITS8(0x400).b0 = 1;
  BITS8(0x400).b1 = 1;
  BITS8(0x400).b2 = 1;
  BITS8(0x400).b5 = 1;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 0x40;
  IO8(0x62) = 0;
  IO8(0x420) = 0;
  return;
}
