/* @k10d FUN_000f86a4 @ 0x000f86a4
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f86a4(void)
{
  IO8(0xa4) = 0xa7;
  IO8(0xa0) = 0xee;
  IO8(0x9f) = 0x6a;
  return;
}
