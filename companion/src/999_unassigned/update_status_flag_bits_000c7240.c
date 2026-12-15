/* @k10d update_status_flag_bits_000c7240 @ 0x000c7240
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally sets or clears specific bits in two status byte variables based on other
 *   flag states.
 * summary:
 *   The function checks a combination of flags in DAT_0003c410, DAT_0003c3c3, DAT_0003c589,
 *   and DAT_0003c190. If these conditions are met, it manipulates bits in DAT_0003c4d2 and
 *   DAT_0003c4d7 based on the state of DAT_0003c022, DAT_0003c000, and DAT_0003c03b. No
 *   external calls are made, and the function only performs bitwise operations on these
 *   global variables.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flag_bits_000c7240(void)

{
  if (((BITS8(0x3c410).b1 != 0)) && (IO8(0x3c3c3) == '\0')) {
    if (((BITS8(0x3c589).b0 != 0)) && ((BITS8(0x3c190).b5 != 0))) {
      BITS8(0x3c4d2).b7 = 1;
    }
    if ((BITS8(0x3c022).b0 == 0)) {
      if ((BITS8(0x3c000).b7 == 0)) {
        BITS8(0x3c4d7).b1 = 1;
      }
      else {
        BITS8(0x3c4d7).b1 = 0;
      }
    }
    else {
      if (((BITS8(0x3c000).b7 == 0)) ||
         (((BITS8(0x3c03b).b7 == 0) && ((BITS8(0x3c4d7).b1 != 0))))) {
        if ((BITS8(0x3c4d2).b5 == 0)) {
          IO8(0x3c4d2) = IO8(0x3c4d2) | 0xa0;
        }
      }
      else {
        BITS8(0x3c4d2).b5 = 0;
      }
      BITS8(0x3c4d7).b1 = 0;
    }
  }
  return;
}
