/* @k10d FUN_000ce5e4 @ 0x000ce5e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ce5e4(void)

{
  compute_clamped_scaled_value();
  af_safox_write_3cc70();
  af_safox_write_3cc2a();
  accumulate_signed_offset();
  return;
}
