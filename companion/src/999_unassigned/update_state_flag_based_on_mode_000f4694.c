/* @k10d update_state_flag_based_on_mode_000f4694 @ 0x000f4694
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets DAT_0003c440 to 4 or 0 based on the values of DAT_0003c3bd and DAT_0003c4d2.
 * summary:
 *   Checks if DAT_0003c3bd is 0 or 4. If so, it checks bit 1 of DAT_0003c4d2. If bit 1 is
 *   clear, it further checks bits in DAT_0003c4df against the value of DAT_0003c3bd. If the
 *   conditions match, it sets DAT_0003c440 to 4 and calls dispatch_based_on_flag, storing
 *   the result in DAT_0003c480 and DAT_0003c481. If bit 1 of DAT_0003c4d2 is set, it sets
 *   DAT_0003c440 to 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_state_flag_based_on_mode_000f4694(void)

{
  undefined4 uVar1;
  
  if ((IO8(0x3c3bd) == '\0') || (IO8(0x3c3bd) == '\x04')) {
    if ((BITS8(0x3c4d2).b1 == 0)) {
      if ((((BITS8(0x3c4df).b2 != 0)) && (IO8(0x3c3bd) == '\0')) ||
         (((BITS8(0x3c4df).b1 != 0) && (IO8(0x3c3bd) == '\x04')))) {
        IO8(0x3c440) = 4;
        uVar1 = dispatch_based_on_flag((uint)IO8(0x3c565));
        IO8(0x3c480) = (undefined1)uVar1;
        IO8(0x3c481) = IO8(0x3c480);
      }
    }
    else {
      IO8(0x3c440) = 0;
    }
  }
  return;
}
