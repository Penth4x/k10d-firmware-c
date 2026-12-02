/* @k10d write_task_control_block_entry @ 0x1000f94c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_task_control_block_entry(short param_1,uint16_t *param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 10;
  *(uint16_t *)(DAT_10011d14/*ROM*/ + iVar1 + -10) = 0xffff;
  *(uint16_t *)(DAT_10011d14/*ROM*/ + iVar1 + -8) = 0xffff;
  *(short *)(DAT_10011d14/*ROM*/ + iVar1 + -4) = (short)*(uint32_t *)(param_2 + 2);
  *(uint16_t *)(DAT_10011d14/*ROM*/ + iVar1 + -6) = *param_2;
  *(short *)(iVar1 + DAT_10011d14/*ROM*/ + -2) = (short)*(uint32_t *)(param_2 + 4);
  return;
}
