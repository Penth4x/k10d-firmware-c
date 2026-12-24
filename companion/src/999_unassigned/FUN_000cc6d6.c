/* @k10d FUN_000cc6d6 @ 0x000cc6d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cc6d6(void)

{
  byte bVar1;
  
  poll_keypad_and_return_status();
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 | 0x18;
  IO8(0x3ce01) = IO8(0x3ce01) & 0xf8;
  return;
}
