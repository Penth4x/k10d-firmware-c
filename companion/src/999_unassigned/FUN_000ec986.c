/* @k10d FUN_000ec986 @ 0x000ec986
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ec986(void)

{
  byte bVar1;
  
  write_masked_field_and_call_two_routines(0x1b,0);
  busy_wait_on_mode_flag(3);
  write_masked_field_and_call_two_routines(0x1b,0);
  BITS8(0x0).b6 = 0;
  if ((((BITS8(0x3c036).b0 == 0)) && ((BITS8(0x3c58b).b6 != 0))) && (IO8(0x3c493) != 0xff)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 4;
    IO8(0x3c38c) = IO8(0x3c38c) | 4;
  }
  busy_wait_on_mode_flag(1);
  busy_wait_on_mode_flag(0xf);
  busy_wait_on_mode_flag(1);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  return;
}
