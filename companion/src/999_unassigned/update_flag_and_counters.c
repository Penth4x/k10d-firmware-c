/* @k10d update_flag_and_counters @ 0x000dcfde
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets bits 4 and 5 in a status word based on paired bit conditions and threshold
 *   comparisons.
 * summary:
 *   The function checks if specific pairs of bits (0,1 and 2,3) are set in DAT_0003c805 and
 *   sets bit 4 (0x10) if so. It then compares values in DAT_0003f36e against differences of
 *   other globals, incrementing counters (DAT_0003c88a-d) and setting bit 5 (0x20) if the
 *   counter exceeds DAT_0003f36f. Finally, it updates two global pointers/values.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_flag_and_counters(void)

{
  if (((BITS8(0x3c805).b0 != 0)) && ((BITS8(0x3c805).b1 != 0))) {
    BITS8(0x3c805).b4 = 1;
  }
  if (((BITS8(0x3c805).b2 != 0)) && ((BITS8(0x3c805).b3 != 0))) {
    BITS8(0x3c805).b4 = 1;
  }
  if (((short)(ushort)IO8(0x3f36e) < (short)(IO16(0x3c814) - IO16(0x3c890))) &&
     (IO8(0x3c88b) = IO8(0x3c88b) + 1, IO8(0x3f36f) < IO8(0x3c88b))) {
    BITS8(0x3c805).b5 = 1;
  }
  if (((short)(IO16(0x3c814) - IO16(0x3c890)) < (short)-(ushort)IO8(0x3f36e)) &&
     (IO8(0x3c88a) = IO8(0x3c88a) + 1, IO8(0x3f36f) < IO8(0x3c88a))) {
    BITS8(0x3c805).b5 = 1;
  }
  if (((short)(ushort)IO8(0x3f36e) < (short)(IO16(0x3c816) - IO16(0x3c892))) &&
     (IO8(0x3c88d) = IO8(0x3c88d) + 1, IO8(0x3f36f) < IO8(0x3c88d))) {
    BITS8(0x3c805).b5 = 1;
  }
  if (((short)(IO16(0x3c816) - IO16(0x3c892)) < (short)-(ushort)IO8(0x3f36e)) &&
     (IO8(0x3c88c) = IO8(0x3c88c) + 1, IO8(0x3f36f) < IO8(0x3c88c))) {
    BITS8(0x3c805).b5 = 1;
  }
  IO16(0x3c890) = IO16(0x3c814);
  IO16(0x3c892) = IO16(0x3c816);
  return;
}
