/* @k10d FUN_000f10c0 @ 0x000f10c0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f10c0(void)
{
  if ((IO8(0x3c339) & 8) != 0) {
    FUN_000dd578();
    IO8(0x3c339) = IO8(0x3c339) & 0xf7;
    call_single_argument_function_000d62e8();
  }
  return;
}
