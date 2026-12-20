/* @k10d teardown_object_at_offset_0x240 @ 0x10468e6e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls four helper functions on fields at offsets 0x240 and 0x244 of the object passed
 *   in param_1.
 * summary:
 *   The function takes a pointer to an object and invokes
 *   cpucom_spi_hw_op_18_a and cpucom_spi_cs_assert on the integer at
 *   offset 0x240. It then calls cpucom_poll_timeout_rst_high on the pointer at offset
 *   0x244, followed by a loop that repeatedly calls cpucom_poll_timeout_rdy_is_low on the
 *   same pointer until it returns zero. The callees are not named, so the specific
 *   subsystem or resource being managed is not determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"

void teardown_object_at_offset_0x240(void *param_1)

{
  int iVar1;
  
  cpucom_spi_hw_op_18_a((CpucomSpiDriver *)(uintptr_t)(*(int *)((int)param_1 + 0x240)));
  cpucom_spi_cs_assert((CpucomSpiDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x240)));
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)param_1 + 0x244)));
  iVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  while (iVar1 != 0) {
    iVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  }
  return;
}
