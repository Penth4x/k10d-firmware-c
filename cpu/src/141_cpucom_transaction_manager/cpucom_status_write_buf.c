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
#include "cpucom_channel.h"

void cpucom_status_write_buf(void *raw_self,int arg2,int arg3)

{
  CpucomStatusCtx *self = (CpucomStatusCtx *)(void *)raw_self;
  uint8_t *buf_ptr;
  const uint8_t *src;
  uint j;
  
  free_cpucom_context(raw_self);
  buf_ptr = self->buf_ptr;
  if (buf_ptr != (uint8_t *)0x0) {
    src = (const uint8_t *)arg2;
    /* Copy arg3 bytes from source to status buffer */
    for (j = 0; j < (uint)arg3; j++) {
      buf_ptr[j] = src[j];
    }
    self->dirty_flag = 1;
  }
  free_cpucom_context_ref(raw_self);
}

