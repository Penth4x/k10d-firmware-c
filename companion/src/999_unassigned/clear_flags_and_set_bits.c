/* @k10d clear_flags_and_set_bits @ 0x000dd500
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Zeros eight global variables and sets specific bits in three other global variables.
 * summary:
 *   The function performs a series of direct memory writes to global variables. It clears
 *   eight 16-bit or 32-bit values at addresses 0x122 through 0x136. It then modifies three
 *   other globals by setting bits: ORing 7 into DAT_00000424, ANDing 0xc6 into DAT_00000008
 *   (clearing bits 0, 1, 5, 6), and ORing 0x39 into DAT_00000408. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_flags_and_set_bits(void)

{
  byte bVar1;
  
  IO16(0x122) = 0x300;
  IO16(0x124) = 0;
  IO16(0x126) = 0x9200;
  IO16(0x12a) = 0x300;
  IO16(0x12c) = 0;
  IO16(0x12e) = 0x9200;
  IO16(0x132) = 0x300;
  IO16(0x134) = 0;
  IO16(0x136) = 0x9200;
  bVar1 = IO8(0x424);
  IO8(0x424) = bVar1 | 7;
  bVar1 = IO8(0x8);
  IO8(0x8) = bVar1 & 199;
  bVar1 = IO8(0x408);
  IO8(0x408) = bVar1 | 0x38;
  bVar1 = IO8(0x8);
  IO8(0x8) = bVar1 & 0xfe;
  bVar1 = IO8(0x408);
  IO8(0x408) = bVar1 | 1;
  return;
}
