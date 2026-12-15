/* @k10d FUN_000ced26 @ 0x000ced26
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ced26(void)
{
  if ((BITS8(0x3c334).b0 != 0)) {
    process_flagged_buffer_groups();
    IO8(0x3c334) = IO8(0x3c334) & 0xfe;
    FUN_000d6216();
  }
  return;
}
