/* @k10d reset_state_and_dispatch @ 0x000d433a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears several state flags and calls one of two handlers based on a 4-bit field.
 * summary:
 *   The function checks bit 7 of DAT_0003f282 to decide whether to copy DAT_0003cc6e or
 *   zero it into DAT_0003cc6f. It then clears DAT_0003cc6e, masks DAT_0003cbef to 0xf0, and
 *   zeros _DAT_0003ce82. Finally, it branches on the lower 4 bits of DAT_0003cf0e to call
 *   either poll_status_and_dispatch_event or compare_two_16bit_values.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reset_state_and_dispatch(void)

{
  if ((IO8(0x3f282) & 0x80) == 0) {
    IO8(0x3cc6f) = IO8(0x3cc6e);
  }
  else {
    IO8(0x3cc6f) = 0;
  }
  IO8(0x3cc6e) = 0;
  IO8(0x3cbef) = IO8(0x3cbef) & 0xf0;
  IO16(0x3ce82) = 0;
  if ((IO8(0x3cf0e) & 0xf) == 0) {
    poll_status_and_dispatch_event();
  }
  else {
    compare_two_16bit_values(__frv_reg_unset(4));
  }
  return;
}
