/* @k10d FUN_000ceb3a @ 0x000ceb3a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ceb3a(void)
{
  if ((IO8(0x3c335) & 1) != 0) {
    IO8(0x3c21f) = 0x20;
    toggle_bit7_of_dat_ce09();
    IO8(0x3c335) = IO8(0x3c335) & 0xfe;
    call_single_argument_wrapper_000d61c6();
  }
  return;
}
