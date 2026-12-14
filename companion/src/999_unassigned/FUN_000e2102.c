/* @k10d FUN_000e2102 @ 0x000e2102
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

signed char FUN_000e2102(uint32_t param_1)

{
  byte bVar1;
  int iVar2;
  
  IO8(0x3c121) = (undefined1)param_1;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xef;
  iVar2 = poll_flag_and_set_state(0x32);
  if (iVar2 == 0) {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 | 0x10;
    wait_and_write_byte_000e0fec(param_1);
    poll_flag_and_set_status(5);
  }
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + '0';
  }
  return IO8(0x3c122);
}
