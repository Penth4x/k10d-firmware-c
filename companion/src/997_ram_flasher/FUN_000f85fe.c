/* @k10d FUN_000f85fe @ 0x000f85fe
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f85fe(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 4;
  do {
    *(undefined1 *)(iVar1 + 0x9c) = 0;
    *(undefined1 *)(iVar1 + 0x9d) = 0;
    *(undefined1 *)(iVar1 + 0x9e) = 0;
    *(undefined1 *)(iVar1 + 0x9f) = 0;
    iVar1 = iVar1 + 4;
    iVar2 = iVar2 + -1;
  } while (0 < iVar2);
  IO8(0x9a) = 0x4f;
  IO8(0x9b) = 0xff;
  IO8(0x98) = 0xf;
  return;
}
