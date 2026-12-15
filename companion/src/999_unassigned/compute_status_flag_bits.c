/* @k10d compute_status_flag_bits @ 0x000c935e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a status word in DAT_0003c373 based on bit fields in DAT_0003c127 and
 *   DAT_0003c464.
 * summary:
 *   The function reads several byte-sized globals (DAT_0003c021, DAT_0003c126,
 *   DAT_0003c127, DAT_0003c461, DAT_0003c464) and uses their bit patterns to set
 *   DAT_0003c373 to 0, 1, or 2. It then conditionally ORs 0x10 or 0x20 into the result
 *   based on further checks of DAT_0003c127 and DAT_0003c464. No memory-mapped I/O or
 *   external calls are made.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void compute_status_flag_bits(void)

{
  if ((BITS8(0x3c021).b0 == 0)) {
    IO8(0x3c373) = 0;
  }
  else if ((BITS8(0x3c127).b0 == 0)) {
    if (((BITS8(0x3c126).b1 == 0)) && (((BITS8(0x3c127).b1 != 0) || ((BITS8(0x3c127).b2 != 0))))) {
      IO8(0x3c373) = 0;
    }
    else if (IO8(0x3c461) == '\x02') {
      IO8(0x3c373) = 2;
    }
    else {
      IO8(0x3c373) = 1;
    }
  }
  else {
    IO8(0x3c373) = 0;
  }
  if (IO8(0x3c464) == '\0') {
    if ((((BITS8(0x3c127).b2 != 0)) || ((BITS8(0x3c127).b1 != 0))) || ((BITS8(0x3c127).b0 != 0))) {
      IO8(0x3c373) = IO8(0x3c373) | 0x20;
    }
  }
  else if (IO8(0x3c464) == '\x01') {
    IO8(0x3c373) = IO8(0x3c373) | 0x20;
  }
  else if (((BITS8(0x3c127).b2 == 0)) && ((BITS8(0x3c127).b1 == 0))) {
    IO8(0x3c373) = IO8(0x3c373) | 0x10;
  }
  else {
    IO8(0x3c373) = IO8(0x3c373) | 0x20;
  }
  return;
}
