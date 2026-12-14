/* @k10d FUN_000f13e8 @ 0x000f13e8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f13e8(void)
{
  if ((IO8(0x3c33d) & 0x80) != 0) {
    IO8(0x3c33d) = IO8(0x3c33d) & 0x7f;
    call_single_argument_function_000d64bc();
  }
  return;
}
