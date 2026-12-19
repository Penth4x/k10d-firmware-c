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

void cpucom_status_update_masked_byte(void *raw_self,int arg2,byte arg3,byte arg4)

{
  CpucomStatusCtx *self = (CpucomStatusCtx *)(void *)raw_self;
  uint8_t *buf_ptr;
  
  free_cpucom_context(raw_self);
  buf_ptr = self->buf_ptr;
  if (buf_ptr != (uint8_t *)0x0) {
    buf_ptr[arg2] = (buf_ptr[arg2] & (byte)(arg4 ^ 0xff)) | (arg3 & arg4);
    self->dirty_flag = 1;
  }
  free_cpucom_context_ref(raw_self);
}

