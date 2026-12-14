/* @k10d FUN_000dfda8 @ 0x000dfda8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dfda8(void)

{
  byte bVar1;
  
  wait_for_two_status_bits();
  busy_wait_on_mode_flag(0x14);
  bVar1 = IO8(0x420);
  IO8(0x420) = bVar1 & 0xfb;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xfb;
  busy_wait_on_mode_flag(1);
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 | 0x20;
  return;
}
