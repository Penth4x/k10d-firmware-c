/* @k10d clear_three_flag_bits @ 0x000eaf66
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears specific bits in three global flag variables using bitwise AND masks.
 * summary:
 *   The function performs three independent bitwise AND operations on global variables
 *   DAT_0003c1eb, DAT_00000401, and DAT_0003c588. It clears bit 7 of DAT_0003c1eb, bit 1 of
 *   DAT_00000401, and bit 2 of DAT_0003c588. No other side effects or function calls are
 *   present.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_three_flag_bits(void)

{
  byte bVar1;
  
  IO8(0x3c1eb) = IO8(0x3c1eb) & 0x7f;
  bVar1 = IO8(0x401);
  IO8(0x401) = bVar1 & 0xfd;
  IO8(0x3c588) = IO8(0x3c588) & 0xfb;
  return;
}
