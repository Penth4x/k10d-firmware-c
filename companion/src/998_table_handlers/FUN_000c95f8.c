/* @k10d FUN_000c95f8 @ 0x000c95f8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c95f8(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar1 = 4;
  iVar3 = 0;
  do {
    IO16(0x3c2ca + iVar3) =
         (*(byte *)(iVar2 + 0x3c530) & 3) + (ushort)(byte)((volatile byte *)0x3c520)[iVar2] * 4;
    IO16(0x3c2cc + iVar3) =
         (*(byte *)(iVar2 + 0x3c531) & 3) + (ushort)(byte)((volatile byte *)0x3c521)[iVar2] * 4;
    IO16(0x3c2ce + iVar3) =
         (*(byte *)(iVar2 + 0x3c532) & 3) + (ushort)(byte)((volatile byte *)0x3c522)[iVar2] * 4;
    IO16(0x3c2d0 + iVar3) =
         (*(byte *)(iVar2 + 0x3c533) & 3) + (ushort)(byte)((volatile byte *)0x3c523)[iVar2] * 4;
    iVar3 = iVar3 + 8;
    iVar2 = iVar2 + 4;
    iVar1 = iVar1 + -1;
  } while (0 < iVar1);
  return;
}
