/* @k10d FUN_000f8646 @ 0x000f8646
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f8646(void)
{
  IO32(0x3e100) = 0;
  IO8(0xa9) = 0x29;
  IO8(0xa8) = 0x29;
  IO8(0xa7) = 0x29;
  IO8(0xa4) = 0;
  IO8(0xa0) = 0;
  IO8(0x9f) = 0;
  return;
}
