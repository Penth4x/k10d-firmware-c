/* @k10d FUN_000c968a @ 0x000c968a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c968a(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 8;
  do {
    (&DAT_0003c2ca)[iVar1] = *(undefined1 *)(iVar1 + 0x3c420);
    (&DAT_0003c2cb)[iVar1] = *(undefined1 *)(iVar1 + 0x3c421);
    (&DAT_0003c2cc)[iVar1] = *(undefined1 *)(iVar1 + 0x3c422);
    (&DAT_0003c2cd)[iVar1] = *(undefined1 *)(iVar1 + 0x3c423);
    iVar1 = iVar1 + 4;
    iVar2 = iVar2 + -1;
  } while (0 < iVar2);
  return;
}
