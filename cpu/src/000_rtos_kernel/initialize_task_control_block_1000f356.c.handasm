/* @k10d initialize_task_control_block_1000f356 @ 0x1000f356
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void initialize_task_control_block_1000f356(int param_1,int param_2)

{
  int r0_in;
  void *puVar1;
  code *pcVar2;
  uint32_t uVar3;
  int iVar4;
  int iVar5;
  int caller_r14;
  
  do {
    *(int *)(param_2 + param_1) = param_2 + param_1;
    iVar5 = param_2 + param_1 + 8;
    *(int *)iVar5 = iVar5;
    iVar5 = param_2 + param_1 + 0x10;
    *(int *)iVar5 = iVar5;
    r0_in = r0_in + -1;
    param_1 = param_1 + 0x18;
  } while (-1 < r0_in);
  iVar4 = 0;
  iVar5 = (int)DAT_10011d1a/*ROM*/;
  *(int *)(caller_r14 + -0x48) = iVar5;
  if (0 < iVar5) {
    iVar5 = 0;
    do {
      puVar1 = (char*)PTR_DAT_10011cbc + iVar5;
      *(void **)(caller_r14 + -0x80) = puVar1;
      *(uint32_t *)(caller_r14 + -0x58) = 4;
      uVar3 = *(uint32_t *)((char*)puVar1 + 4);
      *(uint32_t *)(caller_r14 + -0x50) = 8;
      pcVar2 = *(code **)((char*)puVar1 + 8);
      iVar5 = iVar5 + 0xc;
      *(code **)(caller_r14 + -0x54) = pcVar2;
      (*pcVar2)(uVar3);
      iVar4 = iVar4 + 1;
    } while (iVar4 < DAT_10011d1a/*ROM*/);
  }
  svc_raise_dicr_thunk();
  return;
}
