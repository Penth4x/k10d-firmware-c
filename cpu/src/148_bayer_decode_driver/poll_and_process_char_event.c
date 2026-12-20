/* @k10d poll_and_process_char_event @ 0x1046894c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Polls a queue until empty, then processes a single character event and conditionally
 *   updates state.
 * summary:
 *   The function first calls cpucom_spi_req_is_low in a loop to drain a queue or buffer
 *   associated with param_1+0x240. It then sets up a local structure with pointers to a
 *   character flag and a counter, and calls cpucom_spi_transaction with this structure and
 *   other parameters from param_1. If cpucom_spi_transaction returns a specific value
 *   (DAT_105a7ce8) and the character flag is set to 'A', it calls copy_bytes_to_ring_slot
 *   to update state at param_1+0x210 and returns 1, otherwise it returns 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_spi_driver.h"
#include "cpucom_ring.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t poll_and_process_char_event(void *param_1)

{
  int iVar1;
  uint32_t status;
  uint32_t uVar2;
  int *piVar3;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_28[3];
    uint8_t pad_0_[12];
    uint32_t uStack_10;
    uint8_t pad_1_[3];
    char cStack_9;
  } frame_;
  piVar3 = (int *)frame_.auStack_28;
  iVar1 = cpucom_spi_req_is_low((CpucomSpiDriver *)(uintptr_t)(*(int *)((int)param_1 + 0x240)));
  uVar2 = 0;
  while (iVar1 != 0) {
    iVar1 = cpucom_spi_req_is_low((CpucomSpiDriver *)(uintptr_t)(*(int *)((int)param_1 + 0x240)));
  }
  frame_.cStack_9 = '\0';
  frame_.uStack_10 = 0;
  iVar1 = *(int *)((int)param_1 + 0x240);
  *piVar3 = (int)&frame_.cStack_9;
  piVar3[1] = (int)param_1 + 4;
  piVar3[2] = (int)&frame_.uStack_10;
  status = cpucom_spi_transaction((CpucomSpiDriver *)(uintptr_t)(iVar1), 0, (const uint8_t *)(uintptr_t)((int)param_1 + 0x104), 0, (uint8_t *)*piVar3, (uint8_t *)(uintptr_t)(piVar3[1]), (uint *)piVar3[2]);
  if ((status == _DAT_105a7ce8/*ROM*/) && (frame_.cStack_9 == 'A')) {
    uVar2 = 1;
    cpucom_ring_push((CpucomRing *)((int)param_1 + 0x210), (const void *)((int)param_1 + 4), 0x41, frame_.uStack_10);
  }
  return uVar2;
}
