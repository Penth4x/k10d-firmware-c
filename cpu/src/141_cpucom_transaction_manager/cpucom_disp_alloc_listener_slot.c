/* @k10d cpucom_disp_alloc_listener_slot @ 0x10464850
 * name: verified (ROM-verified: cls_105a7a9c, 4 slots at +0x48, param_2 < 1)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Allocates a listener slot in the 4-slot array at offset +0x48 of cls_105a7a9c.
 *   param_2 must be < 1 (single channel). Returns 1 on success, 0 if no free slot.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_disp_alloc_listener_slot(void *param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_2 < 1) {
    iVar2 = 0;
    iVar3 = param_2 * 0x10;
    iVar1 = iVar3;
    do {
      if (*(int *)((int)param_1 + iVar1 + 0x48) == 0) {
        *(uint32_t *)((int)param_1 + iVar2 * 4 + iVar3 + 0x48) = param_3;
        return 1;
      }
      iVar1 = iVar1 + 4;
      iVar2 = iVar2 + 1;
    } while (iVar1 < iVar3 + 0x10);
  }
  return 0;
}
