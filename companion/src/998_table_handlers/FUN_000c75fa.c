/* @k10d FUN_000c75fa @ 0x000c75fa
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c75fa(int param_1)
{
  if ((param_1 == 0) || (param_1 == 1)) {
    if ((IO8(0x3c4dd) & 2) == 0) {
      IO8(0x3c4dd) = IO8(0x3c4dd) | 2;
    }
    else {
      IO8(0x3c4dd) = IO8(0x3c4dd) & 0xfd;
    }
  }
  return;
}
