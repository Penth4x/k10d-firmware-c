/* @k10d deactivate_object_with_wait_loop @ 0x10468b8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Deactivates an object by calling conditional and unconditional helpers, then waits for
 *   a status flag to clear.
 * summary:
 *   The function branches on param_2 to call either cpucom_spi_hw_op_18_a or
 *   cpucom_spi_hw_op_18_b on a pointer at offset 0x240 of param_1. It then
 *   calls cpucom_spi_cs_assert, cpucom_poll_timeout_rst_high, and
 *   invoke_two_virtual_methods_10469fb6. A loop follows that repeatedly checks a value from
 *   cpucom_poll_timeout_rdy_is_low and calls invoke_virtual_slot_10_1046a018 until the
 *   condition is met, finally calling invoke_virtual_slot_4_10469ffa. The specific
 *   subsystem is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"

void deactivate_object_with_wait_loop(void *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0) {
    cpucom_spi_hw_op_18_a((CpucomSpiDriver *)(uintptr_t)(*(int *)((int)param_1 + 0x240)));
  }
  else {
    cpucom_spi_hw_op_18_b((CpucomSpiDriver *)(uintptr_t)(*(int *)((int)param_1 + 0x240)));
  }
  cpucom_spi_cs_assert((CpucomSpiDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x240)));
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)param_1 + 0x244)));
  invoke_two_virtual_methods_10469fb6(param_1,10);
  iVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  while ((iVar1 != 0 && (iVar1 = invoke_virtual_slot_10_1046a018((int)param_1), iVar1 == 0))) {
    iVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  }
  invoke_virtual_slot_4_10469ffa(param_1);
  return;
}
