/* @k10d FUN_000f129c @ 0x000f129c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f129c(void)
{
  if ((IO8(0x3c33d) & 1) != 0) {
    compute_position_deltas();
    IO8(0x3c33d) = IO8(0x3c33d) & 0xfe;
    call_d5afc_with_0xd0();
  }
  return;
}
