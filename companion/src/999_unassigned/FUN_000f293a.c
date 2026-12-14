/* @k10d FUN_000f293a @ 0x000f293a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t FUN_000f293a(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  undefined4 uStack_18;
  uStack_18 = companion_read_ps();
  __DI();
  uVar2 = IO8(0x420);
  FUN_000f3046(0xc0);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  wait_and_write_byte_000e0fec(5);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 8;
  uVar3 = wait_and_write_byte_000e0fec(0xff);
  configure_two_parameter_state(1,0);
  IO8(0x420) = uVar2;
  companion_write_ps(uStack_18);
  return uVar3;
}
