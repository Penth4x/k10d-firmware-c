/* @k10d map_index_to_level @ 0x000c857e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Maps an input integer to a 0-6 level stored in DAT_0003c450 based on a mode flag.
 * summary:
 *   The function checks the global flag DAT_0003c3ac to select between two different
 *   threshold-based mapping schemes. If the flag is zero, it maps param_1 to levels 0-3 or
 *   6 using thresholds 5, 9, 13, and 17. If the flag is non-zero, it maps param_1 to levels
 *   0-5 or 6 using thresholds 4, 6, 9, 12, 14, and 17. The resulting level is written to
 *   the global variable DAT_0003c450. No other side effects or callees are observed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void map_index_to_level(int param_1)

{
  if (IO8(0x3c3ac) == '\0') {
    if (param_1 < 5) {
      IO8(0x3c450) = 0;
    }
    else if (param_1 < 9) {
      IO8(0x3c450) = 1;
    }
    else if (param_1 < 0xd) {
      IO8(0x3c450) = 2;
    }
    else if (param_1 < 0x11) {
      IO8(0x3c450) = 3;
    }
    else {
      IO8(0x3c450) = 6;
    }
  }
  else if (param_1 < 4) {
    IO8(0x3c450) = 0;
  }
  else if (param_1 < 6) {
    IO8(0x3c450) = 1;
  }
  else if (param_1 < 9) {
    IO8(0x3c450) = 2;
  }
  else if (param_1 < 0xc) {
    IO8(0x3c450) = 3;
  }
  else if (param_1 < 0xe) {
    IO8(0x3c450) = 4;
  }
  else if (param_1 < 0x11) {
    IO8(0x3c450) = 5;
  }
  else {
    IO8(0x3c450) = 6;
  }
  return;
}
