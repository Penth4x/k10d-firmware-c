/* @k10d call_three_times_with_constants @ 0x000ddc54
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Invokes update_bitmask_from_params three times with fixed integer arguments and
 *   DAT_0003f38x pointers.
 * summary:
 *   The function makes three sequential calls to update_bitmask_from_params. The first call
 *   uses arguments 0, 1, and DAT_0003f38b. The second uses 0, 3, and DAT_0003f38d. The
 *   third uses 1, 1, and DAT_0003f389. No other operations or side effects are visible in
 *   the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void call_three_times_with_constants(void)

{
  update_bitmask_from_params(0,1,IO8(0x3f38b));
  update_bitmask_from_params(0,3,IO8(0x3f38d));
  update_bitmask_from_params(1,1,IO8(0x3f389));
  return;
}
