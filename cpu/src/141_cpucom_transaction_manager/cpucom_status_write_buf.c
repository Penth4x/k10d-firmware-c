/* @k10d cpucom_status_write_buf @ 0x104646f4
 * name: verified (ROM-verified: CPUCOM Cmd 0x01, bulk byte copy into buf at +0x10, sets dirty +0x60 = 1)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Performs a bulk byte copy into the CPUCOM Cmd 0x01 status buffer at offset +0x10.
 *   Sets dirty flag +0x60 = 1 to indicate the buffer needs re-submission.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_status_write_buf(void *param_1,int param_2,int param_3)

{
  int iVar1;
  
  free_cpucom_context(param_1);
  iVar1 = *(int *)((int)param_1 + 0x10);
  if (iVar1 != 0) {
    while (param_3 != 0) {
      param_3 = param_3 + -1;
      *(uint8_t *)(param_3 + iVar1) = *(uint8_t *)(param_3 + param_2);
    }
    *(uint8_t *)((int)param_1 + 0x60) = 1;
  }
  free_cpucom_context_ref(param_1);
  return;
}
