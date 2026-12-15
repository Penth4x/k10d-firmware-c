/* @k10d FUN_000f88e8 @ 0x000f88e8
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f88e8(undefined2 param_1)
{
  byte bVar1;
  
  IO16(0xce) = 0;
  IO16(0xc8) = param_1;
  IO16(0xce) = 0x1803;
  bVar1 = IO8(0xcf);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(0xcf);
  }
  IO16(0xce) = 0;
  return;
}
