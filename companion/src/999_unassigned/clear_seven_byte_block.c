/* @k10d clear_seven_byte_block @ 0x000dbbce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Masks the high byte of DAT_0003c805 and zeroes a contiguous 7-byte region at
 *   0x0003c88a.
 * summary:
 *   The function performs a bitwise AND of DAT_0003c805 with 0xc0, preserving only the top
 *   two bits. It then sets DAT_0003c88a through DAT_0003c892 to zero. No other memory
 *   locations are modified and no functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void clear_seven_byte_block(void)

{
  IO8(0x3c805) = IO8(0x3c805) & 0xc0;
  IO8(0x3c88a) = 0;
  IO8(0x3c88b) = 0;
  IO8(0x3c88c) = 0;
  IO8(0x3c88d) = 0;
  IO16(0x3c890) = 0;
  IO16(0x3c892) = 0;
  return;
}
