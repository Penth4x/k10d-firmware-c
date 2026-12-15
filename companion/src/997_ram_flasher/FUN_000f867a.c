/* @k10d FUN_000f867a @ 0x000f867a
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f867a(int param_1)
{
  IO8(0xa0) = *(undefined1 *)(param_1 * 2 + 0x3f330);
  IO8(0x9f) = *(undefined1 *)(param_1 * 2 + 0x3f331);
  return;
}
