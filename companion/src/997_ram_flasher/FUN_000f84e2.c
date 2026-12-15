/* @k10d FUN_000f84e2 @ 0x000f84e2
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

undefined4 FUN_000f84e2(int param_1,int param_2,uint param_3)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (param_3 != 0) {
    iVar2 = 0;
    do {
      FUN_000f858e((volatile unsigned short *)(param_1 + iVar2),*(undefined2 *)(iVar2 + param_2));
      iVar1 = FUN_000f85aa((volatile unsigned short *)(param_1 + iVar2),*(undefined2 *)(iVar2 + param_2));
      if (iVar1 == 0) {
        return 2;
      }
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 2;
    } while (uVar3 < param_3);
  }
  return 0;
}
