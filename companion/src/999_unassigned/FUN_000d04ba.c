/* @k10d FUN_000d04ba @ 0x000d04ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d04ba(int param_1)

{
  byte bVar1;
  
  BITS8(0x3c180).b3 = 0;
  IO8(0x3c186) = IO8(0x3c186) & 0x3f;
  if (param_1 != 0) {
    BITS8(0x3c180).b3 = 1;
    if ((BITS8(0x3cbd2).b4 != 0)) {
      BITS8(0x3c186).b6 = 1;
    }
    if ((BITS8(0x3cbd2).b5 != 0)) {
      BITS8(0x3c186).b7 = 1;
    }
  }
  call_subroutine_with_arg_5();
  __set_il(0x14);
  BITS8(0xd1).b0 = 0;
  BITS8(0xf6).b7 = 0;
  FUN_000d9e2c();
  clear_state_flags_and_dispatch();
  __set_il(0x15);
  BITS8(0xd1).b0 = 1;
  bVar1 = IO8(0xf6);
  IO8(0xf6) = bVar1 | 0x80;
  return;
}
