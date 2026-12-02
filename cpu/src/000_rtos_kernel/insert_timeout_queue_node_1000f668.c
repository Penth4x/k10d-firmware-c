/* @k10d insert_timeout_queue_node @ 0x1000f668
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void insert_timeout_queue_node(short param_1,ushort *param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 0x18;
  *(int *)(DAT_10011cf0/*ROM*/ + iVar1 + -0x18) = DAT_10011cf0/*ROM*/ + iVar1 + -0x18;
  *(uint32_t *)(DAT_10011cf0/*ROM*/ + iVar1 + -8) = *(uint32_t *)(param_2 + 4);
  *(short *)(DAT_10011cf0/*ROM*/ + iVar1 + -0xc) = param_1;
  *(ushort *)(DAT_10011cf0/*ROM*/ + iVar1 + -10) = *param_2 | 8;
  *(uint32_t *)(iVar1 + DAT_10011cf0/*ROM*/ + -4) = *(uint32_t *)(param_2 + 2);
  return;
}
