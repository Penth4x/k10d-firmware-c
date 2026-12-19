/* @k10d cpucom_status_update_masked_byte @ 0x104646b0
 * name: verified (ROM-verified: CPUCOM Cmd 0x01, masked byte write to buf at +0x10, sets dirty +0x60 = 1)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Performs a masked byte write to the CPUCOM Cmd 0x01 status buffer at offset +0x10.
 *   Sets dirty flag +0x60 = 1 to indicate the buffer needs re-submission.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_status_update_masked_byte(void *param_1,int param_2,byte param_3,byte param_4)

{
  int iVar1;
  
  free_cpucom_context(param_1);
  iVar1 = *(int *)((int)param_1 + 0x10);
  if (iVar1 != 0) {
    *(byte *)(param_2 + iVar1) = *(byte *)(param_2 + iVar1) & (param_4 ^ 0xff) | param_3 & param_4;
    *(uint8_t *)((int)param_1 + 0x60) = 1;
  }
  free_cpucom_context_ref(param_1);
  return;
}
