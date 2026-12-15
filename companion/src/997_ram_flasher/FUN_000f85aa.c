/* @k10d FUN_000f85aa @ 0x000f85aa
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

undefined4 FUN_000f85aa(volatile unsigned short *param_1,unsigned short param_2)
{
  undefined4 uVar1;
  undefined2 uStack_a;
  
  uVar1 = 1;
  do {
    uStack_a = *param_1;
    if ((uStack_a & 0x80) == (param_2 & 0x80)) {
      uStack_a = 0;
      break;
    }
  } while ((uStack_a & 0x20) == 0);
  if (((uStack_a & 0x20) != 0) && ((*param_1 & 0x80) != (param_2 & 0x80))) {
    FUN_000f8556();
    uVar1 = 0;
  }
  return uVar1;
}
