/* @k10d FUN_000ca81c @ 0x000ca81c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca81c(void)
{
  byte bVar1;
  
  IO8(0x3c3ed) = IO8(0x3c284);
  bVar1 = IO8(0x3c41d) | 0x20;
  if (2 < IO8(0x3c284)) {
    bVar1 = IO8(0x3c41d) & 0xdf;
  }
  IO8(0x3c41d) = bVar1;
  return;
}
