/* @k10d FUN_000f1030 @ 0x000f1030
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1030(void)
{
  if ((IO8(0x3c339) & 1) != 0) {
    set_bit_1_and_5_in_three_flags();
    IO8(0x3c339) = IO8(0x3c339) & 0xfe;
    FUN_000d62ca();
  }
  return;
}
