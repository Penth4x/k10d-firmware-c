/* @k10d FUN_000f1334 @ 0x000f1334
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1334(void)
{
  if ((IO8(0x3c33d) & 0x10) != 0) {
    compute_scaled_values();
    IO8(0x3c33d) = IO8(0x3c33d) & 0xef;
    FUN_000d6492();
  }
  return;
}
