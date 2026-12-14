/* @k10d FUN_000ceda6 @ 0x000ceda6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ceda6(void)
{
  if ((IO8(0x3c334) & 0x10) != 0) {
    FUN_000ce5e4();
    IO8(0x3c334) = IO8(0x3c334) & 0xef;
    call_single_argument_wrapper_000d623e();
  }
  return;
}
