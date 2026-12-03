/* @k10d clear_dormant_task_state @ 0x1000d07e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void clear_dormant_task_state(void)

{
  int iVar1;
  int *piVar2;
  uint32_t in_stack_00000008;
  uint32_t uStack0000000c;
  uint32_t uStack00000010;
  uint32_t in_stack_00000014;
  
  *DAT_10011c5c/*ROM*/ = 0;
  uStack0000000c = in_stack_00000008;
  piVar2 = (int *)((uint)_DAT_6a003758 * 4 + 0x6a003778);
  iVar1 = *piVar2;
  if (((iVar1 == -0x33) || (iVar1 == -0x31)) || (iVar1 == -0x32)) {
    *piVar2 = 0;
  }
  uStack00000010 = in_stack_00000014;
  lens_fw_update_stub_1053708a();
  return;
}
