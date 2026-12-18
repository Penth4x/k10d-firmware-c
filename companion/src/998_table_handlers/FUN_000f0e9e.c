/* @k10d FUN_000f0e9e @ 0x000f0e9e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0e9e(void)
{
  IO8(0x3c2ca) = 0;
  IO8(0x3c2cb) = 0;
  IO8(0x3c2cc) = 0;
  IO8(0x3c2cd) = 0;
  IO8(0x3c2ce) = 0;
  IO8(0x3c2cf) = 0;
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    poll_input_and_fill_buffer(0x82,0x21,(volatile void *)&DAT_0003c160,6);
    IO8(0x3c2ca) = IO8(0x3c160);
    IO8(0x3c2cb) = IO8(0x3c161);
    IO8(0x3c2cc) = IO8(0x3c162);
    IO8(0x3c2cd) = IO8(0x3c163);
    IO8(0x3c2ce) = IO8(0x3c164) & 3;
    IO8(0x3c2cf) = IO8(0x3c165);
  }
  return;
}
