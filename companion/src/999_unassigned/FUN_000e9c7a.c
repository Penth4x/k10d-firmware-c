/* @k10d FUN_000e9c7a @ 0x000e9c7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e9c7a(void)

{
  byte bVar1;
  
  write_initial_state_flags();
  wait_and_copy_byte();
  bVar1 = IO8(0x40a);
  IO8(0x40a) = bVar1 & 0xfe;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 4;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 1;
  IO8(0x62) = 0x10;
  IO8(0x420) = 0;
  return;
}
