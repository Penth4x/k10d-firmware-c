/* @k10d clear_dat_0003c180_block @ 0x000c2028
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Masks specific bits in DAT_0003c180/181/186 and zeroes the remaining bytes in the
 *   0x0003c180-0x0003c18c range.
 * summary:
 *   The function performs bitwise AND operations on DAT_0003c180 (keeping bit 3),
 *   DAT_0003c181 (keeping bits 6-7), and DAT_0003c186 (keeping bits 6-7). It then sets
 *   DAT_0003c182 through DAT_0003c185 and DAT_0003c187 through DAT_0003c18c to zero. No
 *   callees are invoked, and the role of the DAT_0003c180 block is not determinable from
 *   the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_dat_0003c180_block(void)

{
  IO8(0x3c180) = IO8(0x3c180) & 8;
  IO8(0x3c181) = IO8(0x3c181) & 0xc0;
  IO8(0x3c186) = IO8(0x3c186) & 0xc0;
  IO8(0x3c182) = 0;
  IO8(0x3c183) = 0;
  IO8(0x3c184) = 0;
  IO8(0x3c185) = 0;
  IO8(0x3c187) = 0;
  IO8(0x3c188) = 0;
  IO8(0x3c189) = 0;
  IO8(0x3c18a) = 0;
  IO8(0x3c18b) = 0;
  IO8(0x3c18c) = 0;
  return;
}
