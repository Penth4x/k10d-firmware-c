/* @k10d FUN_000ced66 @ 0x000ced66
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ced66(void)
{
  if ((BITS8(0x3c334).b2 != 0)) {
    clamp_product_to_16bit_000d1ef8();
    IO8(0x3c334) = IO8(0x3c334) & 0xfb;
    FUN_000d622a();
  }
  return;
}
