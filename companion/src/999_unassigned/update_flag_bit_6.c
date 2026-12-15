/* @k10d update_flag_bit_6 @ 0x000f6030
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally sets or clears bit 6 of the byte at DAT_0003c4b5 based on bits in
 *   DAT_0003c4d0 and DAT_0003c4d3.
 * summary:
 *   The function reads DAT_0003c4b5 and conditionally modifies bit 6 (0x40) based on the
 *   state of bit 5 (0x20) in DAT_0003c4d0 and bit 4 (0x10) in DAT_0003c4d3. If specific
 *   conditions are met, it sets bit 6; otherwise, it clears it. The result is written back
 *   to DAT_0003c4b5. No other side effects or callees are involved.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_flag_bit_6(void)

{
  byte bVar1;
  
  if (((((BITS8(0x3c4d0).b5 != 0)) || (bVar1 = IO8(0x3c4b5), (BITS8(0x3c4d3).b4 != 0))) &&
      (bVar1 = IO8(0x3c4b5) | 0x40, (BITS8(0x3c4d0).b5 != 0))) &&
     (((BITS8(0x3c4d3).b4 != 0) && ((BITS8(0x3c028).b2 == 0))))) {
    bVar1 = IO8(0x3c4b5) & 0xbf;
  }
  IO8(0x3c4b5) = bVar1;
  return;
}
