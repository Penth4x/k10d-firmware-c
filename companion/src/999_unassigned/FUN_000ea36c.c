/* @k10d FUN_000ea36c @ 0x000ea36c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000ea36c(void)

{
  byte bVar1;
  
  IO16(0x3c202) = 0;
  FUN_000ed7b6();
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 | 1;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 | 2;
  FUN_000d5642(0x14);
  initialize_timer_state_block();
  bVar1 = IO8(0x57);
  IO8(0x57) = bVar1 & 0xfd;
  if (IO8(0x3c579) != 0xff) {
    IO16(0x56) = 0;
    IO16(0x56) = 0xd08;
    IO16(0x50) = IO8(0x3c579) - 1;
    if (IO8(0x3c579) == 0) {
      IO16(0x50) = 0;
    }
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 | 2;
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 | 1;
    __EI();
  }
  return;
}
