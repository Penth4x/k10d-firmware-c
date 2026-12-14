/* @k10d FUN_000d0fa6 @ 0x000d0fa6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d0fa6(uint16_t param_1)

{
  byte bVar1;
  undefined4 uStack_10;
  uStack_10 = companion_read_ps();
  __DI();
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 0xf;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 0x10;
  IO8(0x62) = 0x10;
  update_ram_byte_bits(0xb);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x60;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xe0 | 0x10;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 4;
  write_two_byte_status_pair(param_1);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xfb;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  companion_write_ps(uStack_10);
  return;
}
