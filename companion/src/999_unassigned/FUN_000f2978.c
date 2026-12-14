/* @k10d FUN_000f2978 @ 0x000f2978
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f2978(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined4 uStack_10;
  uStack_10 = companion_read_ps();
  __DI();
  uVar2 = IO8(0x420);
  FUN_000f3046(0xc0);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  wait_and_write_byte_000e0fec(6);
  configure_two_parameter_state(1,0);
  IO8(0x420) = uVar2;
  companion_write_ps(uStack_10);
  return;
}
