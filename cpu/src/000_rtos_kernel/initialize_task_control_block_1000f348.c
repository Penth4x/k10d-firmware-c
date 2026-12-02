/* @k10d initialize_task_control_block_1000f348 @ 0x1000f348
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_task_control_block_1000f348(void)

{
  int iVar1;
  void *puVar2;
  code *pcVar3;
  int iVar4;
  uint32_t uVar5;
  int caller_r14;
  
  _DAT_6a000030 = 0x6a000000;
  iVar1 = 1;
  iVar4 = 0;
  do {
    *(int *)(iVar4 + 0x6a000000) = iVar4 + 0x6a000000;
    *(int *)(iVar4 + 0x6a000008) = iVar4 + 0x6a000008;
    *(int *)(iVar4 + 0x6a000010) = iVar4 + 0x6a000010;
    iVar1 = iVar1 + -1;
    iVar4 = iVar4 + 0x18;
  } while (-1 < iVar1);
  iVar4 = 0;
  iVar1 = (int)DAT_10011d1a/*ROM*/;
  *(int *)(caller_r14 + -0x48) = iVar1;
  if (0 < iVar1) {
    iVar1 = 0;
    do {
      puVar2 = (char*)PTR_DAT_10011cbc + iVar1;
      *(void **)(caller_r14 + -0x80) = puVar2;
      *(uint32_t *)(caller_r14 + -0x58) = 4;
      uVar5 = *(uint32_t *)((char*)puVar2 + 4);
      *(uint32_t *)(caller_r14 + -0x50) = 8;
      pcVar3 = *(code **)((char*)puVar2 + 8);
      iVar1 = iVar1 + 0xc;
      *(code **)(caller_r14 + -0x54) = pcVar3;
      (*pcVar3)(uVar5);
      iVar4 = iVar4 + 1;
    } while (iVar4 < DAT_10011d1a/*ROM*/);
  }
  svc_raise_dicr_thunk();
  return;
}
