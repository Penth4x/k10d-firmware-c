/* @k10d initialize_timeout_queue_node_1000f778 @ 0x1000f778
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void initialize_timeout_queue_node_1000f778(int param_1,uint16_t *param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 0x10;
  *(uint16_t *)(DAT_10011d08/*ROM*/ + iVar1 + -0x10) = 0xffff;
  *(uint16_t *)(DAT_10011d08/*ROM*/ + iVar1 + -0xe) = 0xffff;
  *(int *)(DAT_10011d08/*ROM*/ + iVar1 + -8) = DAT_10011d08/*ROM*/ + iVar1 + -8;
  *(int *)(DAT_10011d08/*ROM*/ + iVar1 + -4) = DAT_10011d08/*ROM*/ + iVar1 + -8;
  *(uint16_t *)(iVar1 + DAT_10011d08/*ROM*/ + -0xc) = *param_2;
  return;
}
