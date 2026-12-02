/* @k10d allocate_kernel_object_1000e4e0 @ 0x1000e4e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t allocate_kernel_object_1000e4e0(uint param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = rtos_can_dispatch();
  if (iVar1 == 0) {
    if (param_1 < 0x80000000/*SDRAM*/) {
      ready_list_unlink(_DAT_6a003758);
      iVar1 = (int)_DAT_6a003758;
      *(uint8_t *)(_DAT_6a003758 * 0x44 + 0x6a001c06) = 4;
      *(uint8_t *)(iVar1 * 0x44 + 0x6a001c07) = 1;
      subtract_timeout_from_queue(param_1);
      uVar2 = 0;
    }
    else {
      uVar2 = E_PAR;
    }
  }
  else {
    uVar2 = E_CTX;
  }
  return uVar2;
}
