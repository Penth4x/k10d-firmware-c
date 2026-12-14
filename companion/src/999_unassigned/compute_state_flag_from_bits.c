/* @k10d compute_state_flag_from_bits @ 0x000c704e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes a value into DAT_0003c467 based on bit tests of several DAT globals and sets a
 *   high bit in DAT_0003c4de.
 * summary:
 *   The function performs a series of bitwise checks on DAT_0003c4dd, DAT_0003c464,
 *   DAT_0003c127, DAT_0003c114, DAT_0003c393, DAT_0003c3b8, and DAT_0003ce00. Depending on
 *   the results, it assigns either DAT_0003c468, 0, or 6 to DAT_0003c467. It then copies
 *   this value to DAT_0003c46a. Finally, if specific conditions are met (bit 4 of
 *   DAT_0003c393 clear, DAT_0003c3b8 zero, DAT_0003c464 != DAT_0003c465, and bits 5-7 of
 *   DAT_0003ce00 clear), it sets bit 7 of DAT_0003c4de. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void compute_state_flag_from_bits(void)

{
  if (((IO8(0x3c4dd) & 1) == 0) || (IO8(0x3c464) != '\x02')) {
    if ((((IO8(0x3c127) & 2) == 0) && ((IO8(0x3c127) & 4) == 0)) &&
       ((((((IO8(0x3c127) & 0x10) == 0 && ((IO8(0x3c127) & 0x40) == 0)) &&
          ((IO8(0x3c127) & 0x80) == 0)) || ((IO8(0x3c114) & 1) != 0)) && (IO8(0x3c464) != '\x01'))))
    {
      if (IO8(0x3c464) == '\x02') {
        IO8(0x3c467) = IO8(0x3c468);
      }
      else {
        IO8(0x3c467) = 0;
      }
    }
    else {
      IO8(0x3c467) = 6;
    }
  }
  else {
    IO8(0x3c467) = IO8(0x3c468);
  }
  IO8(0x3c46a) = IO8(0x3c467);
  if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c3b8) == '\0')) &&
     ((IO8(0x3c464) != IO8(0x3c465) && ((IO8(0x3ce00) & 0xe0) == 0)))) {
    IO8(0x3c4de) = IO8(0x3c4de) | 0x80;
  }
  return;
}
