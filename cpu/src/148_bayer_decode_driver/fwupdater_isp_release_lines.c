/* @k10d fwupdater_isp_release_lines @ 0x1046910a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a subsystem, waits for a status flag to clear, then performs cleanup.
 * summary:
 *   The function takes a pointer to a state structure and accesses fields at offsets 0x240
 *   and 0x244. It calls cpucom_spi_cs_assert and cpucom_poll_timeout_rst_low on these
 *   fields, then polls cpucom_poll_timeout_rdy_is_high in a loop until it returns zero.
 *   Finally, it calls cpucom_spi_cs_deassert and cpucom_spi_hw_op_18_a,
 *   likely to release or finalize the subsystem state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"

void fwupdater_isp_release_lines(void *param_1)

{
  int iVar1;
  
  cpucom_spi_cs_assert((CpucomSpiDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x240)));
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)param_1 + 0x244)));
  iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  while (iVar1 != 0) {
    iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  }
  cpucom_spi_cs_deassert((CpucomSpiDriver *)(uintptr_t)(*(void **)((int)param_1 + 0x240)));
  cpucom_spi_hw_op_18_a((CpucomSpiDriver *)(uintptr_t)(*(int *)((int)param_1 + 0x240)));
  return;
}
