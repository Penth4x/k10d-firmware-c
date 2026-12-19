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
#include "cpucom_channel.h"

void cpucom_status_update_masked_byte(void *param_1,int param_2,byte param_3,byte param_4)

{
  uint8_t *buf_ptr;
  
  free_cpucom_context(param_1);
  buf_ptr = cpucom_status_get_buf_ptr((int)param_1);
  if (buf_ptr != (uint8_t *)0x0) {
    buf_ptr[param_2] = (buf_ptr[param_2] & (byte)(param_4 ^ 0xff)) | (param_3 & param_4);
    cpucom_status_set_dirty((int)param_1, 1);
  }
  free_cpucom_context_ref(param_1);
}

