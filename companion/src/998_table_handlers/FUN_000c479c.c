/* @k10d FUN_000c479c @ 0x000c479c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c479c(void)
{
  if (((IO8(0x3c18f) & 0x20) == 0) || ((IO8(0x3c18f) & 4) != 0)) {
    IO8(0x3c184) = IO8(0x3c184) | 0x80;
  }
  else {
    IO8(0x3c184) = IO8(0x3c184) | 0x10;
  }
  IO8(0x3c185) = IO8(0x3c185) | 0x80;
  return;
}
