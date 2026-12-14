/* @k10d FUN_000f0a9a @ 0x000f0a9a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0a9a(void)
{
  IO16(0x3c2ca) = IO16(0x3ce82);
  IO16(0x3ce84) = IO16(0x3ce86);
  IO16(0x3c2cc) = IO16(0x3ce86);
  IO16(0x3c2ce) = IO16(0x3cbf0);
  IO8(0x3c2d0) = IO8(0x3ce8c);
  IO8(0x3c2d1) = IO8(0x3ce8d);
  IO8(0x3c2d2) = IO8(0x3cb80);
  IO8(0x3c2d3) = IO8(0x3cb9b);
  IO8(0x3c2d4) = IO8(0x3cbd4);
  IO8(0x3c2d5) = IO8(0x3cc6e);
  return;
}
