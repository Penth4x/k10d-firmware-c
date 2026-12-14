/* @k10d FUN_000f11fe @ 0x000f11fe
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f11fe(void)
{
  if ((IO8(0x3c338) & 0x10) != 0) {
    clear_six_word_globals_000dbb52();
    IO8(0x3c338) = IO8(0x3c338) & 0xef;
    FUN_000d635e();
  }
  return;
}
