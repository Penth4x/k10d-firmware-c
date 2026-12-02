/* @k10d terminate_current_task @ 0x1000e4f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t terminate_current_task(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint caller_r8;
  
  if (param_1 == 0) {
    if (caller_r8 < 0x80000000/*SDRAM*/) {
      ready_list_unlink(_DAT_6a003758);
      iVar1 = (int)_DAT_6a003758;
      *(uint8_t *)(_DAT_6a003758 * 0x44 + 0x6a001c06) = 4;
      *(uint8_t *)(iVar1 * 0x44 + 0x6a001c07) = 1;
      subtract_timeout_from_queue(caller_r8);
      uVar2 = 0;
    }
    else {
      uVar2 = 0xffffffef;
    }
  }
  else {
    uVar2 = 0xffffffe7;
  }
  return uVar2;
}
