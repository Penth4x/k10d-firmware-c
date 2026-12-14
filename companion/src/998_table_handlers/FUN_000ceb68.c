/* @k10d FUN_000ceb68 @ 0x000ceb68
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ceb68(void)
{
  if ((IO8(0x3c335) & 2) != 0) {
    IO8(0x3c21f) = 0x21;
    toggle_bit7_of_dat_ce09();
    IO8(0x3c335) = IO8(0x3c335) & 0xfd;
    call_d5afc_with_0x91();
  }
  return;
}
