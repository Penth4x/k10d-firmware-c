/* @k10d dispatch_task_entry_point @ 0x1000f3a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_task_entry_point(void)

{
  int iVar1;
  code *pcVar2;
  uint32_t uVar3;
  int caller_r8;
  short *caller_r9;
  int caller_r10;
  int *caller_r11;
  int caller_r14;
  
  while (caller_r8 = caller_r8 + 1, caller_r8 < *caller_r9) {
    iVar1 = *caller_r11 + caller_r10;
    *(int *)(caller_r14 + -0x80) = iVar1;
    *(uint32_t *)(caller_r14 + -0x58) = 4;
    uVar3 = *(uint32_t *)(iVar1 + 4);
    *(uint32_t *)(caller_r14 + -0x50) = 8;
    pcVar2 = *(code **)(iVar1 + 8);
    caller_r10 = caller_r10 + 0xc;
    *(code **)(caller_r14 + -0x54) = pcVar2;
    (*pcVar2)(uVar3);
  }
  svc_raise_dicr_thunk();
  return;
}
