/* @k10d clear_state_block @ 0x000dbb00
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Zeroes a group of global variables and sets one to 1.
 * summary:
 *   The function writes zero to eight global variables (DAT_0003c820 through DAT_0003c888)
 *   and sets DAT_0003c884 to 1. It has no callees and no arguments. The specific role of
 *   these globals is not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void clear_state_block(void)

{
  IO32(0x3c820) = 0;
  IO32(0x3c824) = 0;
  IO32(0x3c840) = 0;
  IO32(0x3c848) = 0;
  IO32(0x3c844) = 0;
  IO32(0x3c84c) = 0;
  IO16(0x3c80a) = 0;
  IO16(0x3c886) = 0;
  IO16(0x3c888) = 0;
  IO16(0x3c884) = 1;
  return;
}
