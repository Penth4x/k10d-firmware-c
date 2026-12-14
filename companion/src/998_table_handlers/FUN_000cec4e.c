/* @k10d FUN_000cec4e @ 0x000cec4e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cec4e(void)
{
  if ((IO8(0x3c335) & 0x10) != 0) {
    IO16(0x3ce40) = (ushort)IO8(0x3c3fb);
    IO8(0x3c21f) = 0x24;
    FUN_000ce4da();
    IO8(0x3c335) = IO8(0x3c335) & 0xef;
    call_single_argument_function_000d61ee();
  }
  return;
}
