/* @k10d clear_flag_bits_in_globals_000d5a9e @ 0x000d5a9e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in several global byte variables and sets others to fixed values.
 * summary:
 *   The function performs a series of bitwise AND and OR operations on global variables at
 *   low addresses (DAT_00000402, DAT_00000003, etc.). It clears bit 7 of DAT_00000402,
 *   clears the lower two bits of DAT_00000003, sets the lower two bits of DAT_00000403, and
 *   sets bit 6 of DAT_0000040a. It also zeroes DAT_00000423 and sets DAT_000000c2 to 0x10.
 *   No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_flag_bits_in_globals_000d5a9e(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x402);
  IO8(0x402) = bVar1 & 0x7f;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xfc;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 3;
  IO8(0x423) = 0;
  IO8(0xc2) = 0x10;
  IO8(0xc0) = 0;
  IO8(0xc3) = 0xb0;
  IO8(0xc7) = 0;
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0xbf;
  bVar1 = IO8(0x40a);
  IO8(0x40a) = bVar1 | 0x40;
  bVar1 = IO8(0x42a);
  IO8(0x42a) = bVar1 & 0xbf;
  bVar1 = IO8(0x405);
  IO8(0x405) = bVar1 & 0xfe;
  bVar1 = IO8(0xd1);
  IO8(0xd1) = bVar1 & 0xfe;
  return;
}
