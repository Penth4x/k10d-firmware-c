/* @k10d initialize_queue_node_1000f904 @ 0x1000f904
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void initialize_queue_node_1000f904(short param_1,uint16_t *param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 0xe;
  *(uint16_t *)(DAT_10011d04/*ROM*/ + iVar1 + -0xe) = 0xffff;
  *(uint16_t *)(DAT_10011d04/*ROM*/ + iVar1 + -0xc) = 0xffff;
  *(uint16_t *)(DAT_10011d04/*ROM*/ + iVar1 + -6) = *param_2;
  *(uint16_t *)(DAT_10011d04/*ROM*/ + iVar1 + -4) = param_2[1];
  *(uint16_t *)(iVar1 + DAT_10011d04/*ROM*/ + -2) = 0;
  return;
}
