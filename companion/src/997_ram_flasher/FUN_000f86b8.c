/* @k10d FUN_000f86b8 @ 0x000f86b8
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f86b8(void)
{
  int iVar1;
  
  iVar1 = (IO32(0x3e100) >> 2) * 3;
  IO8(0xa9) = *(undefined1 *)(iVar1 + 0x3f33a);
  IO8(0xa8) = *(undefined1 *)(iVar1 + 0x3f33b);
  IO8(0xa7) = *(undefined1 *)(iVar1 + 0x3f33c);
  IO32(0x3e100) = IO32(0x3e100) + 1;
  return;
}
