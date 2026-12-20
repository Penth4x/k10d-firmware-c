/* @k10d cpucom_spi_wait_req_low @ 0x10465f24
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed wait_for_cpucom_byte_ready)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Polls the CPUCOM transaction context until the SPI channel is ready for the next byte
 *   transfer.
 * summary:
 *   Checks a flag in the transaction context (offset 0x14) via test_flag_clear_if_active.
 *   If active, it loops calling cpucom_spi_timer_expired to check status; if a condition is met,
 *   it calls cpucom_spi_has_error and cpucom_spi_set_error to handle completion or error states. Used by
 *   cpucom_spi_xfer to synchronize byte transfers over the SPI-like channel at 0x5c004040.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_spi_wait_req_low(void *param_1)

{
  bool bVar2;
  int iVar1;
  
  bVar2 = test_flag_clear_if_active(*(void **)((int)param_1 + 0x14));
  if (bVar2) {
    do {
      iVar1 = cpucom_spi_timer_expired(param_1);
      if (iVar1 != 0) {
        bVar2 = cpucom_spi_has_error(param_1);
        if (bVar2) {
          return;
        }
        cpucom_spi_set_error(param_1,1);
        return;
      }
      bVar2 = test_flag_clear_if_active(*(void **)((int)param_1 + 0x14));
    } while (bVar2);
  }
  return;
}
