/* @k10d wait_for_flag_clear @ 0x000e2318
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls an unknown status function until it returns non-zero or a timeout occurs, setting
 *   a one-time initialization flag.
 * summary:
 *   The function checks bit 1 of DAT_00000008 to ensure it runs only once. It clears bit 2
 *   of DAT_0000000b and sets bit 1 of DAT_00000008. It then calls test_bit2_of_dat_00000008
 *   in a loop up to 0x15a0 times, breaking if the return value is non-zero. If the loop
 *   completes without a non-zero return, it calls clear_flag_bit1_in_global. The function
 *   returns the value of bit 1 of DAT_00000008.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint wait_for_flag_clear(void)

{
  byte bVar1;
  int iVar2;
  short sVar3;
  
  bVar1 = IO8(0x8);
  if ((bVar1 & 2) == 0) {
    bVar1 = IO8(0xb);
    IO8(0xb) = bVar1 & 0xfb;
    bVar1 = IO8(0x8);
    IO8(0x8) = bVar1 | 2;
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
      clear_flag_bit1_in_global();
    }
  }
  bVar1 = IO8(0x8);
  return (bVar1 & 3) >> 1;
}
