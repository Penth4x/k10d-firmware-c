/* @k10d FUN_000cc4cc @ 0x000cc4cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000cc4cc(void)

{
  compute_position_delta(IO16(0x3cc6a));
  clear_bits_and_shift_global();
  IO8(0x3ce02) = IO8(0x3ce02) & 0x8f;
  if ((BITS8(0x3cb80).b0 != 0)) {
    IO8(0x3ce02) = IO8(0x3ce02) | 0x40;
  }
  set_status_flag_and_notify(IO8(0x3ce02) & 0xc ^ 4);
  return;
}
