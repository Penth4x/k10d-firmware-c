/* @k10d FUN_000cecc2 @ 0x000cecc2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cecc2(void)
{
  if ((IO8(0x3c335) & 0x40) != 0) {
    IO16(0x3ce40) = (ushort)IO8(0x3c3fd);
    call_single_function_with_global();
    IO8(0x3c335) = IO8(0x3c335) & 0xbf;
    call_subroutine_with_arg_0x96();
  }
  return;
}
