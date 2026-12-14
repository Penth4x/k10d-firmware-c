/* @k10d FUN_000f121e @ 0x000f121e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f121e(void)
{
  int iVar1;
  
  if ((IO8(0x3c338) & 0x20) != 0) {
    iVar1 = 0;
    do {
      FUN_000d5642(1);
      compute_position_deltas();
      write_two_words_to_param_offset_000f22a4(iVar1);
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < 0x400);
    IO8(0x3c338) = IO8(0x3c338) & 0xdf;
    FUN_000d636c();
  }
  return;
}
