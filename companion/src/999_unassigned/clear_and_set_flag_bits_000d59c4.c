/* @k10d clear_and_set_flag_bits_000d59c4 @ 0x000d59c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears and sets specific bits in multiple global byte variables and zeroes a small
 *   block of memory.
 * summary:
 *   The function performs a series of bitwise AND/OR operations on various DAT_ globals to
 *   clear or set individual bits. It also initializes a contiguous block of 8 bytes at
 *   0x0003c330 to zero. No callees are invoked, and the specific roles of the modified
 *   globals are not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void clear_and_set_flag_bits_000d59c4(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x402);
  IO8(0x402) = bVar1 & 0x7f;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xfe | 2;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 3;
  IO8(0x423) = 0;
  IO8(0xc2) = 0x10;
  IO8(0xc0) = 0;
  IO8(0xc3) = 0xb2;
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
  bVar1 = IO8(0xd3);
  IO8(0xd3) = bVar1 & 0xfc | 2;
  IO8(0x455) = 0x10;
  IO16(0x3c330) = 0;
  IO16(0x3c332) = 0;
  IO16(0x3c334) = 0;
  IO16(0x3c336) = 0;
  IO16(0x3c338) = 0;
  IO16(0x3c33a) = 0;
  IO16(0x3c33c) = 0;
  IO16(0x3c33e) = 0;
  IO8(0x3c321) = 0;
  bVar1 = IO8(0xd0);
  IO8(0xd0) = bVar1 & 0xfe;
  bVar1 = IO8(0xd1);
  IO8(0xd1) = bVar1 | 1;
  return;
}
