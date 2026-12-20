/* @k10d process_object_state_transition_10468c92 @ 0x10468c92
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Performs a state transition on an object by calling a sequence of helper functions on
 *   its sub-objects and polling a status field.
 * summary:
 *   The function takes an object pointer (param_1) and a mode flag (param_2). It calls
 *   cpucom_spi_cs_deassert on the sub-object at offset 0x240, then conditionally calls
 *   cpucom_spi_hw_op_18_a or cpucom_spi_hw_op_18_b based on
 *   param_2. It then calls cpucom_poll_timeout_rst_low on the sub-object at offset 0x244,
 *   followed by invoke_two_virtual_methods_10469fb6 with a constant argument. It enters a
 *   loop polling cpucom_poll_timeout_rdy_is_high on the 0x244 sub-object until a condition
 *   is met, calling invoke_virtual_slot_10_1046a018 in the loop body. Finally, it calls
 *   invoke_virtual_slot_4_10469ffa and cpucom_spi_hw_op_18_a before
 *   returning. The specific camera subsystem is not identifiable from the available
 *   information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"

void process_object_state_transition_10468c92(int param_1,int param_2)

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
  invoke_two_virtual_methods_10469fb6((void *)param_1,10);
  iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)(param_1 + 0x244)));
  while ((iVar1 != 0 && (iVar1 = invoke_virtual_slot_10_1046a018(param_1), iVar1 == 0))) {
    iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)(param_1 + 0x244)));
  }
  invoke_virtual_slot_4_10469ffa((void *)param_1);
  cpucom_spi_hw_op_18_a((CpucomSpiDriver *)(uintptr_t)(*(int *)(param_1 + 0x240)));
  return;
}
