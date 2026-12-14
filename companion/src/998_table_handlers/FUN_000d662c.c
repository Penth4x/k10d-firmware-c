/* @k10d FUN_000d662c @ 0x000d662c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d662c(void)
{
  if (IO8(0x3c284) == '\0') {
    IO8(0x3c330) = IO8(0x3c330) & 0xdf;
  }
  else {
    IO8(0x3c330) = IO8(0x3c330) | 0x20;
  }
  return;
}
