/* @k10d FUN_000f86f6 @ 0x000f86f6
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f86f6(void)
{
  IO8(0xa9) = 0x79;
  IO8(0xa8) = 100;
  IO8(0xa7) = 0x6e;
  IO8(0xa4) = 0;
  IO8(0xa0) = 0;
  IO8(0x9f) = 0;
  return;
}
