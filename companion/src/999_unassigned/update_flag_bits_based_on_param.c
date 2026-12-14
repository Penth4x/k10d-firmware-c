/* @k10d update_flag_bits_based_on_param @ 0x000cc53e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally sets or clears specific bits in two global byte variables based on
 *   param_1 and a status flag.
 * summary:
 *   The function first calls process_status_update with a bit from DAT_0003cb80. If the
 *   result is zero, it checks bit 6 (0x40) of DAT_0003c101 against param_1. If they match
 *   (both 0 or both non-zero), it clears bits 3 and 4 of DAT_0000000f and sets bit 3 (value
 *   8) in DAT_00000005. Otherwise, it clears the same bits in DAT_0000000f and sets bit 4
 *   (value 0x10) in DAT_00000005. The role of the global variables is not determinable from
 *   the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_flag_bits_based_on_param(int param_1)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = process_status_update(IO8(0x3cb80) & 1);
  if (iVar2 == 0) {
    bVar1 = IO8(0x5);
    IO8(0x5) = bVar1 | 0x18;
    if (((param_1 == 0) && ((IO8(0x3c101) & 0x40) != 0)) ||
       ((param_1 != 0 && ((IO8(0x3c101) & 0x40) == 0)))) {
      bVar1 = IO8(0xf);
      IO8(0xf) = bVar1 & 0xf7;
      bVar1 = IO8(0xf);
      IO8(0xf) = bVar1 & 0xef;
      bVar1 = IO8(0x5);
      IO8(0x5) = bVar1 & 0xe7 | 8;
    }
    else {
      bVar1 = IO8(0xf);
      IO8(0xf) = bVar1 & 0xf7;
      bVar1 = IO8(0xf);
      IO8(0xf) = bVar1 & 0xef;
      bVar1 = IO8(0x5);
      IO8(0x5) = bVar1 & 0xe7 | 0x10;
    }
  }
  return;
}
