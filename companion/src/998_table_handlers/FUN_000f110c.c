/* @k10d FUN_000f110c @ 0x000f110c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f110c(void)
{
  if ((IO8(0x3c339) & 0x20) != 0) {
    execute_sequential_delay_loops();
    IO8(0x3c339) = IO8(0x3c339) & 0xdf;
    FUN_000d62fc();
  }
  return;
}
