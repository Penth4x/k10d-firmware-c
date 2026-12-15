/* @k10d FUN_000c47fc @ 0x000c47fc
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c47fc(void)
{
  if (((BITS8(0x3c18f).b5 == 0)) || ((BITS8(0x3c18f).b2 != 0))) {
    BITS8(0x3c184).b7 = 1;
  }
  else {
    BITS8(0x3c184).b4 = 1;
  }
  IO8(0x3c185) = IO8(0x3c185) | 0xa0;
  return;
}
