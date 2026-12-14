/* @k10d FUN_000f0f66 @ 0x000f0f66
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0f66(void)
{
  IO8(0x3c072) = IO8(0x3c284);
  IO8(0x3c073) = IO8(0x3c285);
  IO8(0x3c074) = IO8(0x3c286);
  IO8(0x3c075) = IO8(0x3c287);
  copy_bytes_and_update_flag();
  IO8(0x3c081) = 0;
  return;
}
