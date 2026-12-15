/* @k10d FUN_000ecd00 @ 0x000ecd00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000ecd00(void)

{
  byte bVar2;
  uint uVar1;
  
  bVar2 = IO8(0x3c564) + 3;
  uVar1 = divide_two_integers((uint)bVar2,8);
  IO16(0x3c1e2) =
       (short)(((uint)(byte)((uint8_t *)&DAT_000fc6e8)[bVar2 & 7] << (((uint8_t *)&DAT_000fc6ed)[uVar1 & 0xff] & 0xf)) <<
              1);
  if ((BITS8(0x3c4de).b0 == 0)) {
    IO16(0x3c1e0) = *(undefined2 *)(((uint8_t *)&DAT_000fc704) + ((uVar1 & 0xff) - 3) * 2);
  }
  else {
    IO16(0x3c1e0) = 0;
  }
  IO16(0x3c1e4) = IO16(0x3f3e6) & 0x7fff;
  return;
}
