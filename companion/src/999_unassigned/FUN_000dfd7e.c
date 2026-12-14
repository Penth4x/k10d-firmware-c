/* @k10d FUN_000dfd7e @ 0x000dfd7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dfd7e(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 4;
  busy_wait_on_mode_flag(1);
  bVar1 = IO8(0x420);
  IO8(0x420) = bVar1 | 4;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 & 0xdf;
  busy_wait_on_mode_flag(1);
  wait_for_two_status_bits();
  return;
}
