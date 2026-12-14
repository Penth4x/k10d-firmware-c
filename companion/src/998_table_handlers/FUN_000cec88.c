/* @k10d FUN_000cec88 @ 0x000cec88
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cec88(void)
{
  if ((IO8(0x3c335) & 0x20) != 0) {
    IO16(0x3ce40) = (ushort)IO8(0x3c3fc);
    IO8(0x3c21f) = 0x25;
    FUN_000ce4da();
    IO8(0x3c335) = IO8(0x3c335) & 0xdf;
    FUN_000d61f8();
  }
  return;
}
