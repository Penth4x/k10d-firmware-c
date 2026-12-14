/* @k10d clear_bit_flags_in_dat_block @ 0x000d5936
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears and sets specific bits in a series of DAT_0000xxxx global variables.
 * summary:
 *   The function performs a sequence of bitwise AND and OR operations on multiple global
 *   variables (DAT_00000402, DAT_00000003, etc.) to modify their bit patterns. It also
 *   assigns specific constant values to several other globals (e.g., DAT_00000423 = 0,
 *   DAT_000000c2 = 0x10). No callees are invoked, and the specific role of these globals is
 *   not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_bit_flags_in_dat_block(void)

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
  IO8(0x451) = 0x1f;
  IO8(0x452) = 0x1f;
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
  bVar1 = IO8(0xd3);
  IO8(0xd3) = bVar1 & 0xfc | 2;
  IO8(0x455) = 0x10;
  IO16(0x14e) = 0;
  return;
}
