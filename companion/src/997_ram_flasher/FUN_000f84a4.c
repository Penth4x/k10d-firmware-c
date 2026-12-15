/* @k10d FUN_000f84a4 @ 0x000f84a4
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

undefined4 FUN_000f84a4(int param_1)
{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  FUN_000f8560((volatile unsigned short *)(param_1));
  iVar1 = FUN_000f85aa((volatile unsigned short *)(param_1),0xffff);
  if (iVar1 == 0) {
    uVar2 = 1;
  }
  else {
    FUN_000f8560((volatile unsigned short *)(param_1 + 2));
    iVar1 = FUN_000f85aa((volatile unsigned short *)(param_1 + 2),0xffff);
    if (iVar1 == 0) {
      uVar2 = 1;
    }
  }
  return uVar2;
}
