/* @k10d fwupdater_isp_enter_timeout @ 0x10468b8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Deactivates an object by calling conditional and unconditional helpers, then waits for
 *   a status flag to clear.
 * summary:
 *   The function branches on param_2 to call either cpucom_spi_hw_op_18_a or
 *   cpucom_spi_hw_op_18_b on a pointer at offset 0x240 of param_1. It then
 *   calls cpucom_spi_cs_assert, cpucom_poll_timeout_rst_high, and
 *   fwupdater_timer_start_ms. A loop follows that repeatedly checks a value from
 *   cpucom_poll_timeout_rdy_is_low and calls fwupdater_timer_expired until the
 *   condition is met, finally calling fwupdater_timer_stop. The specific
 *   subsystem is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"

void fwupdater_isp_enter_timeout(void *param_1,int param_2)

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
  fwupdater_timer_start_ms(param_1,10);
  iVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  while ((iVar1 != 0 && (iVar1 = fwupdater_timer_expired((int)param_1), iVar1 == 0))) {
    iVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  }
  fwupdater_timer_stop(param_1);
  return;
}
