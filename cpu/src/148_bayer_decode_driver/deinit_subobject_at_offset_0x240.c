/* @k10d deinit_subobject_at_offset_0x240 @ 0x10468f46
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a sequence of six helper functions on the sub-object pointer stored at offset
 *   0x240 of the input object.
 * summary:
 *   The function takes a pointer to a parent object and extracts two sub-object pointers
 *   from offsets 0x240 and 0x244. It calls cpucom_spi_hw_op_18_a and
 *   cpucom_spi_cs_deassert on the first sub-object, then calls
 *   cpucom_poll_timeout_rst_high on the second. It then enters two polling loops,
 *   repeatedly calling cpucom_poll_timeout_rdy_is_low and cpucom_poll_timeout_rdy_is_high
 *   on the second sub-object until they return zero. Finally, it calls
 *   cpucom_poll_timeout_rst_low on the second sub-object. The pattern suggests a shutdown or
 *   cleanup sequence for a hardware module or driver state, possibly waiting for operations
 *   to complete before finalizing.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"

void deinit_subobject_at_offset_0x240(void *param_1)

{
  int iVar1;
  
  cpucom_spi_hw_op_18_a((CpucomSpiDriver *)(uintptr_t)(*(int *)((int)param_1 + 0x240)));
  cpucom_spi_cs_deassert((CpucomSpiDriver *)(uintptr_t)(*(void **)((int)param_1 + 0x240)));
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)param_1 + 0x244)));
  iVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  while (iVar1 != 0) {
    iVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  }
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)param_1 + 0x244)));
  iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  while (iVar1 != 0) {
    iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  }
  return;
}
