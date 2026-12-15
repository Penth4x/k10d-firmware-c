/* @k10d FUN_000f871c @ 0x000f871c
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f871c(int param_1)
{
  IO8(0xa9) = 0x79;
  IO8(0xa8) = 0x5f;
  IO8(0xa7) = *(undefined1 *)(param_1 + 0x3f355);
  return;
}
