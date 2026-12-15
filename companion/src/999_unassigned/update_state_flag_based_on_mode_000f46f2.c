/* @k10d update_state_flag_based_on_mode_000f46f2 @ 0x000f46f2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets DAT_0003c440 to 5 or 0 based on the values of DAT_0003c3bd and bit flags in
 *   DAT_0003c4d2 and DAT_0003c4df.
 * summary:
 *   The function checks if DAT_0003c3bd is 0 or 4. If so, it inspects bit 1 of
 *   DAT_0003c4d2. If that bit is clear, it further checks specific combinations of bits in
 *   DAT_0003c4df and the value of DAT_0003c3bd. If the conditions match, it sets
 *   DAT_0003c440 to 5 and calls dispatch_on_flag_zero_000f3f7a with DAT_0003c564 as an
 *   argument. If bit 1 of DAT_0003c4d2 is set, it sets DAT_0003c440 to 0. The role of the
 *   specific data globals is not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_state_flag_based_on_mode_000f46f2(void)

{
  undefined4 uVar1;
  
  if ((IO8(0x3c3bd) == '\0') || (IO8(0x3c3bd) == '\x04')) {
    if ((BITS8(0x3c4d2).b1 == 0)) {
      if ((((BITS8(0x3c4df).b2 != 0)) && (IO8(0x3c3bd) == '\x04')) ||
         (((BITS8(0x3c4df).b1 != 0) && (IO8(0x3c3bd) == '\0')))) {
        IO8(0x3c440) = 5;
        uVar1 = dispatch_on_flag_zero_000f3f7a((uint)IO8(0x3c564));
        IO8(0x3c47e) = (undefined1)uVar1;
      }
    }
    else {
      IO8(0x3c440) = 0;
    }
  }
  return;
}
