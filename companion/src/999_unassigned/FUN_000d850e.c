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
  byte bVar2;
  
  do {
  } while ((DAT_00000004 & 8) == 0);
  do {
  } while ((DAT_00000004 & 8) != 0);
  DAT_0000013e = DAT_0000013e & 0x7f;
  busy_wait_on_mode_flag(4);
  bVar2 = DAT_00000085;
  bVar1 = DAT_00000079;
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0x0;
  IO16(0x86) = 0x8223;
  DAT_00000079 = DAT_00000079 | 2;
  DAT_00000085 = DAT_00000085 | 2;
  do {
  } while ((bVar1 & 0x40) == 0);
  do {
  } while ((bVar2 & 0x40) == 0);
  do {
  } while ((DAT_00000004 & 8) != 0);
  return;
}
