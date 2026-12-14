/* @k10d update_status_flag_bits_000f3996 @ 0x000f3996
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates a status flag byte and a related state byte based on the value of a control
 *   variable.
 * summary:
 *   The function clears bit 2 of DAT_0003c4d6 and copies DAT_0003c449 to DAT_0003c447. It
 *   then conditionally sets bit 2 of DAT_0003c4d6 if DAT_0003c449 is 4 or 5, or clears
 *   DAT_0003c447 if DAT_0003c449 is 1 and a bit in DAT_0003c4de is set. Finally, it resets
 *   both variables if DAT_0003c390 is 2 and a specific bit pattern in DAT_0003c394 matches.
 *   No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flag_bits_000f3996(void)

{
  IO8(0x3c4d6) = IO8(0x3c4d6) & 0xfb;
  IO8(0x3c447) = IO8(0x3c449);
  if ((IO8(0x3c449) == '\x04') || (IO8(0x3c449) == '\x05')) {
    IO8(0x3c4d6) = IO8(0x3c4d6) | 4;
  }
  else if ((IO8(0x3c449) == '\x01') && ((IO8(0x3c4de) & 1) != 0)) {
    IO8(0x3c447) = '\0';
  }
  if ((IO8(0x3c390) == '\x02') && ((IO8(0x3c394) & 0xf) >> 2 == 2)) {
    IO8(0x3c4d6) = IO8(0x3c4d6) & 0xfb;
    IO8(0x3c447) = '\0';
  }
  return;
}
