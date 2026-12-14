/* @k10d FUN_000d850e @ 0x000d850e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d850e(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x4);
  }
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  bVar1 = IO8(0x13e);
  IO8(0x13e) = bVar1 & 0x7f;
  busy_wait_on_mode_flag(4);
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0;
  IO16(0x86) = 0x8223;
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 | 2;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 2;
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  bVar1 = IO8(0x85);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x85);
  }
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  return;
}
