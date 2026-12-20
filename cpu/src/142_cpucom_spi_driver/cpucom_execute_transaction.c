/* @k10d cpucom_execute_transaction @ 0x10466c94
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a full SPI transaction sequence on the companion chip, including setup, data
 *   transfer, and line-clear wait.
 * summary:
 *   Calls a series of setup functions (cpucom_poll_timeout_reset_hw,
 *   cpucom_poll_timeout_req_high, cpucom_poll_timeout_rst_high) to prepare the
 *   transaction context. Invokes cpucom_wait_line_set with a 1000ms timeout
 *   to initiate the transfer, then signals completion via cpucom_spi_driver_configure_hw on a
 *   field at offset 0x34. If the initial transfer did not succeed (iVar1 != 0), it calls
 *   cpucom_wait_line_clear to ensure the handshake line is clear before returning the
 *   status.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_execute_transaction(void *param_1)

{
  int iVar1;
  
  cpucom_poll_timeout_reset_hw(param_1);
  cpucom_poll_timeout_req_high(param_1);
  cpucom_poll_timeout_rst_high(param_1);
  iVar1 = cpucom_wait_line_set(param_1,1000);
  cpucom_spi_driver_configure_hw(*(void **)((int)param_1 + 0x34),1);
  cpucom_poll_timeout_rst_low(param_1);
  if (iVar1 == 0) {
    iVar1 = cpucom_wait_line_clear(param_1,1000);
  }
  return iVar1;
}
