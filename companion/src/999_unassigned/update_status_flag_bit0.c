/* @k10d update_status_flag_bit0 @ 0x000e5e40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 0 of DAT_0003c021 and conditionally sets it based on a complex state machine
 *   of other DAT globals.
 * summary:
 *   The function first clears bit 0 of DAT_0003c021. It then evaluates a nested series of
 *   bitwise checks on DAT_0003c037, DAT_0003c127, DAT_0003c126, DAT_0003c143, DAT_0003c101,
 *   and DAT_0003c12c. If specific combinations of these bits are met, it sets bit 0 of
 *   DAT_0003c021. No external functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flag_bit0(void)

{
  BITS8(0x3c021).b0 = 0;
  if ((IO8(0x3c037) & 0x3f) >> 4 != 1) {
    if ((BITS8(0x3c127).b7 == 0)) {
      if (((BITS8(0x3c126).b5 == 0)) || ((BITS8(0x3c143).b6 == 0))) {
        if ((BITS8(0x3c127).b5 == 0)) {
          if (((BITS8(0x3c127).b3 == 0)) && ((BITS8(0x3c126).b1 == 0))) {
            BITS8(0x3c021).b0 = 1;
          }
          else if ((BITS8(0x3c101).b7 != 0)) {
            BITS8(0x3c021).b0 = 1;
          }
        }
        else if ((BITS8(0x3c12c).b6 != 0)) {
          BITS8(0x3c021).b0 = 1;
        }
      }
      else if ((BITS8(0x3c143).b5 == 0)) {
        if ((BITS8(0x3c101).b7 != 0)) {
          BITS8(0x3c021).b0 = 1;
        }
      }
      else if ((BITS8(0x3c12d).b0 != 0)) {
        BITS8(0x3c021).b0 = 1;
      }
    }
    else if ((BITS8(0x3c12d).b0 != 0)) {
      BITS8(0x3c021).b0 = 1;
    }
  }
  return;
}
