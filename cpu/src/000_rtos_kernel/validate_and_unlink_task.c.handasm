/* @k10d validate_and_unlink_task @ 0x1000e4fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t validate_and_unlink_task(void)

{
  int iVar1;
  uint32_t uVar2;
  uint caller_r8;
  
  if (caller_r8 < 0x80000000/*SDRAM*/) {
    ready_list_unlink(_DAT_6a003758);
    iVar1 = (int)_DAT_6a003758;
    *(uint8_t *)(_DAT_6a003758 * 0x44 + 0x6a001c06) = 4;
    *(uint8_t *)(iVar1 * 0x44 + 0x6a001c07) = 1;
    subtract_timeout_from_queue(caller_r8);
    uVar2 = 0;
  }
  else {
    uVar2 = E_PAR;
  }
  return uVar2;
}
