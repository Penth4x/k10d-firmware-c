/* @k10d FUN_000d6984 @ 0x000d6984
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6984(void)
{
  IO8(0x3c332) = IO8(0x3c332) | 2;
  process_camera_state_flags_000c4a56();
  return;
}
