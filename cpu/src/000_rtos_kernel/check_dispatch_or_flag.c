/* @k10d check_dispatch_or_flag @ 0x1000e75a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool check_dispatch_or_flag(void)

{
  int iVar1;
  
  iVar1 = rtos_dispatch_allowed_chk();
  return iVar1 != 0 || DAT_6a003aa8 != '\0';
}
