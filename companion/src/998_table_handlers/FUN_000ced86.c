/* @k10d FUN_000ced86 @ 0x000ced86
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ced86(void)
{
  if ((BITS8(0x3c334).b3 != 0)) {
    conditional_call_two_routines();
    IO8(0x3c334) = IO8(0x3c334) & 0xf7;
    call_single_argument_function_000d6234();
  }
  return;
}
