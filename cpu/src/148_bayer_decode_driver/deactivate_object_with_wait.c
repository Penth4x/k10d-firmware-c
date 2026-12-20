/* @k10d deactivate_object_with_wait @ 0x10468b26
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Deactivates an object by calling conditional and unconditional helpers on its fields,
 *   then waits for a status field to clear.
 * summary:
 *   The function takes an object pointer and a flag. If the flag is zero, it calls
 *   cpucom_spi_hw_op_18_a on the object's field at offset 0x240; otherwise
 *   it calls cpucom_spi_hw_op_18_b on the same field. It then
 *   unconditionally calls cpucom_spi_cs_assert on that field and
 *   cpucom_poll_timeout_rst_high on the field at offset 0x244. Finally, it enters a busy-
 *   wait loop calling cpucom_poll_timeout_rdy_is_low on the 0x244 field until it returns
 *   zero. The specific subsystem is not identifiable from the available information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"

void deactivate_object_with_wait(void *param_1,int param_2)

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
  iVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  while (iVar1 != 0) {
    iVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  }
  return;
}
