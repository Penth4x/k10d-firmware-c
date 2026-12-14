/* @k10d FUN_000eb9a4 @ 0x000eb9a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000eb9a4(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xcf);
  IO8(0xcf) = bVar1 & 0xfe;
  IO16(0xce) = 0;
  IO16(0xc8) = IO16(0x3c1e2);
  IO16(0xce) = 0x412;
  if (IO16(0x3c1e4) == 0) {
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xfe;
  }
  else if ((IO8(0x3f3e6) & 0x80) == 0) {
    IO16(0x56) = 0;
    IO16(0x50) = IO16(0x3c1e4);
    IO16(0x56) = 0x802;
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xfe;
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 | 1;
    bVar1 = IO8(0x57);
    while ((bVar1 & 4) == 0) {
      bVar1 = IO8(0x57);
    }
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 & 0xfe;
  }
  else {
    if ((uint)IO16(0x3c1e4) * 4 < (uint)IO16(0x3c1e2)) {
      IO16(0xc8) = IO16(0x3c1e2) + IO16(0x3c1e4) * -4;
      bVar1 = IO8(0x2);
      IO8(0x2) = bVar1 & 0xfe;
    }
    if ((uint)IO16(0x3c1e4) * 4 - (uint)IO16(0x3c1e2) == 0) {
      bVar1 = IO8(0x2);
      IO8(0x2) = bVar1 & 0xfc;
    }
    if ((uint)IO16(0x3c1e2) <= (uint)IO16(0x3c1e4) * 4 &&
        (uint)IO16(0x3c1e4) * 4 - (uint)IO16(0x3c1e2) != 0) {
      IO16(0x56) = 0;
      IO16(0x50) = IO16(0x3c1e4) * 4 - IO16(0x3c1e2);
      IO16(0x56) = 0x402;
      bVar1 = IO8(0x2);
      IO8(0x2) = bVar1 & 0xfd;
      bVar1 = IO8(0x57);
      IO8(0x57) = bVar1 | 1;
      bVar1 = IO8(0x57);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x57);
      }
      bVar1 = IO8(0x57);
      IO8(0x57) = bVar1 & 0xfe;
      bVar1 = IO8(0x2);
      IO8(0x2) = bVar1 & 0xfe;
      bVar1 = IO8(0xcf);
      IO8(0xcf) = bVar1 | 4;
    }
  }
  bVar1 = IO8(0xcf);
  if ((bVar1 & 4) == 0) {
    bVar1 = IO8(0xcf);
    IO8(0xcf) = bVar1 | 1;
  }
  if (IO8(0x3c564) < 0x81) {
    IO16(0x56) = 0;
    IO16(0x50) = 40000;
    IO16(0x56) = 0x402;
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 | 1;
  }
  return;
}
