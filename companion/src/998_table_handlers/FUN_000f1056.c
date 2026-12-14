/* @k10d FUN_000f1056 @ 0x000f1056
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1056(void)
{
  if ((IO8(0x3c339) & 2) != 0) {
    dispatch_three_subcalls((int)IO16(0x3c81a),(int)IO16(0x3c81c),(int)IO16(0x3c81e));
    IO8(0x3c339) = IO8(0x3c339) & 0xfd;
    call_single_argument_function_000d62d4();
  }
  return;
}
