/* @k10d FUN_000cee06 @ 0x000cee06
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cee06(void)
{
  if ((IO8(0x3c334) & 0x80) != 0) {
    empty_stub_000ce620();
    IO8(0x3c334) = IO8(0x3c334) & 0x7f;
    FUN_000d625c();
  }
  return;
}
