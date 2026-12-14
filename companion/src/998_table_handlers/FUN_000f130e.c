/* @k10d FUN_000f130e @ 0x000f130e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f130e(void)
{
  if ((IO8(0x3c33d) & 8) != 0) {
    update_two_offset_values();
    IO8(0x3c33d) = IO8(0x3c33d) & 0xf7;
    call_single_argument_function_000d6484();
  }
  return;
}
