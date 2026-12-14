/* @k10d wait_for_flag_with_timeout_000e22da @ 0x000e22da
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls an unknown status function until it returns non-zero or a counter expires,
 *   setting a one-shot flag.
 * summary:
 *   Checks bit 2 of DAT_0000000b; if clear, clears bit 3 of DAT_00000008 and sets bit 2 of
 *   DAT_0000000b. It then calls test_bit2_of_dat_00000008 in a loop up to 0x15a0 times
 *   until it returns non-zero. If the loop times out (counter reaches 0), it calls
 *   clear_bit2_and_bit7_flags. Returns the value of bit 2 of DAT_0000000b.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint wait_for_flag_with_timeout_000e22da(void)

{
  byte bVar1;
  int iVar2;
  short sVar3;
  
  bVar1 = IO8(0xb);
  if ((bVar1 & 4) == 0) {
    bVar1 = IO8(0x8);
    IO8(0x8) = bVar1 & 0xfd;
    bVar1 = IO8(0xb);
    IO8(0xb) = bVar1 | 4;
    sVar3 = -0x15a0;
    iVar2 = test_bit2_of_dat_00000008();
    if (iVar2 == 0) {
      do {
        sVar3 = sVar3 + -1;
        iVar2 = test_bit2_of_dat_00000008();
        if (iVar2 != 0) break;
      } while (sVar3 != 0);
    }
    if (sVar3 == 0) {
      clear_bit2_and_bit7_flags();
    }
  }
  bVar1 = IO8(0xb);
  return (bVar1 & 7) >> 2;
}
