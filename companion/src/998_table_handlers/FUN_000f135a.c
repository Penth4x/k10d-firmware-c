/* @k10d FUN_000f135a @ 0x000f135a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f135a(void)
{
  if ((IO8(0x3c33d) & 0x20) != 0) {
    clamp_and_store_short_value();
    IO8(0x3c33d) = IO8(0x3c33d) & 0xdf;
    call_single_argument_wrapper_000d64a0();
  }
  return;
}
