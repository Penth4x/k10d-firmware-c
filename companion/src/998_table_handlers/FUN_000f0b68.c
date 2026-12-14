/* @k10d FUN_000f0b68 @ 0x000f0b68
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0b68(void)
{
  IO8(0x3c2ca) = IO8(0x3c388);
  IO8(0x3c2cb) = IO8(0x3c389);
  IO16(0x3c2cc) = IO16(0x3c38a);
  IO8(0x3c2ce) = IO8(0x3c129);
  IO8(0x3c2cf) = IO8(0x3c102);
  IO8(0x3c2d0) = IO8(0x3c108);
  IO8(0x3c2d1) = IO8(0x3c109);
  IO8(0x3c2d2) = IO8(0x3c10d);
  IO8(0x3c2d3) = IO8(0x3c118);
  IO8(0x3c2d4) = IO8(0x3c11e);
  return;
}
