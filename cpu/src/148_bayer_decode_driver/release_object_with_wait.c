/* @k10d release_object_with_wait @ 0x10468c1a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Releases two sub-objects at offsets 0x240 and 0x244, waiting for the second to become
 *   idle before finalizing.
 * summary:
 *   The function calls cpucom_spi_cs_deassert on the pointer at param_1+0x240, then
 *   conditionally calls cpucom_spi_hw_op_18_a or
 *   cpucom_spi_hw_op_18_b based on param_2. It then calls
 *   cpucom_poll_timeout_rst_low on the pointer at param_1+0x244 and loops calling
 *   cpucom_poll_timeout_rdy_is_high until it returns 0, suggesting a wait-for-idle or drain
 *   operation. Finally, it calls cpucom_spi_hw_op_18_a again on the first
 *   sub-object. The pattern suggests a cleanup or deactivation sequence for a composite
 *   object with two components.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"

void release_object_with_wait(int param_1,int param_2)

{
  int iVar1;
  
  cpucom_spi_cs_deassert((CpucomSpiDriver *)(uintptr_t)(*(void **)(param_1 + 0x240)));
  if (param_2 == 1) {
    cpucom_spi_hw_op_18_a((CpucomSpiDriver *)(uintptr_t)(*(int *)(param_1 + 0x240)));
  }
  else {
    cpucom_spi_hw_op_18_b((CpucomSpiDriver *)(uintptr_t)(*(int *)(param_1 + 0x240)));
  }
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)(param_1 + 0x244)));
  iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)(param_1 + 0x244)));
  while (iVar1 != 0) {
    iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)(param_1 + 0x244)));
  }
  cpucom_spi_hw_op_18_a((CpucomSpiDriver *)(uintptr_t)(*(int *)(param_1 + 0x240)));
  return;
}
