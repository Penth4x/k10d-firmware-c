/* @k10d FUN_000dfd2c @ 0x000dfd2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dfd2c(void)

{
  byte bVar1;
  undefined4 uStack_14;
  uStack_14 = companion_read_ps();
  __DI();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 4;
  busy_wait_on_mode_flag(1);
  bVar1 = IO8(0x420);
  IO8(0x420) = bVar1 | 4;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 & 0xdf;
  busy_wait_on_mode_flag(1);
  IO8(0x3c217) = 0x80;
  wait_for_two_status_bits();
  busy_wait_on_mode_flag(0x14);
  bVar1 = IO8(0x420);
  IO8(0x420) = bVar1 & 0xfb;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xfb;
  busy_wait_on_mode_flag(1);
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 | 0x20;
  companion_write_ps(uStack_14);
  return;
}
