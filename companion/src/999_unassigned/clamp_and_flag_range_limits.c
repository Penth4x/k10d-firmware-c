/* @k10d clamp_and_flag_range_limits @ 0x000dc68e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Compares limit values against scaled thresholds, updates the limits, and sets
 *   corresponding bits in a status word.
 * summary:
 *   The function performs six comparisons between values at 0x0003f380-0x0003f386 (scaled
 *   by 0x100) and limit values at 0x0003c830, 0x0003c834, and 0x0003c880. When a limit is
 *   outside the scaled range, it updates the limit to the scaled value and sets a specific
 *   bit (1, 2, 4, or 8) in the status word at 0x0003c805. No callees are invoked; the
 *   function only reads and writes to these global variables.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void clamp_and_flag_range_limits(void)

{
  if (IO16(0x3f382) * 0x100 < IO32(0x3c830)) {
    IO8(0x3c805) = IO8(0x3c805) | 2;
    IO32(0x3c830) = IO16(0x3f382) * 0x100;
  }
  if (IO32(0x3c830) < IO16(0x3f380) * 0x100) {
    IO8(0x3c805) = IO8(0x3c805) | 1;
    IO32(0x3c830) = IO16(0x3f380) * 0x100;
  }
  if (IO16(0x3f386) * 0x100 < IO32(0x3c834)) {
    IO8(0x3c805) = IO8(0x3c805) | 8;
    IO32(0x3c834) = IO16(0x3f386) * 0x100;
  }
  if (IO32(0x3c834) < IO16(0x3f384) * 0x100) {
    IO8(0x3c805) = IO8(0x3c805) | 4;
    IO32(0x3c834) = IO16(0x3f384) * 0x100;
  }
  if (IO16(0x3f386) * 0x100 < IO32(0x3c880)) {
    IO8(0x3c805) = IO8(0x3c805) | 8;
    IO32(0x3c880) = IO16(0x3f386) * 0x100;
  }
  if (IO32(0x3c880) < IO16(0x3f384) * 0x100) {
    IO8(0x3c805) = IO8(0x3c805) | 4;
    IO32(0x3c880) = IO16(0x3f384) * 0x100;
  }
  return;
}
