/* @k10d FUN_000f0d7a @ 0x000f0d7a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0d7a(void)
{
  uint uVar1;
  
  uVar1 = 8;
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    (&DAT_0003c2ca)[uVar1] = *(undefined1 *)((int)&DAT_000ffbf8 + uVar1);
  } while (uVar1 != 0);
  IO8(0x3c2d1) = IO8(0x3c018) & 0xf;
  return;
}
