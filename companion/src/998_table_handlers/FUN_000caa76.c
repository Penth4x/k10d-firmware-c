/* @k10d FUN_000caa76 @ 0x000caa76
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000caa76(void)
{
  IO8(0x3c3ff) = IO8(0x3c284);
  if ((IO8(0x3c284) == '\0') || ((IO8(0x3c391) & 2) == 0)) {
    IO8(0x3c4dd) = IO8(0x3c4dd) & 0xfe;
  }
  else {
    IO8(0x3c4dd) = IO8(0x3c4dd) | 1;
  }
  IO8(0x3c41d) = IO8(0x3c41d) & 0xf7;
  return;
}
