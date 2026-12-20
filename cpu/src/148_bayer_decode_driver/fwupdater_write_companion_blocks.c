/* @k10d fwupdater_write_companion_blocks @ 0x104689e0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Iterates up to 32 times, calling a write helper with an incrementing offset and
 *   checking the result.
 * summary:
 *   The function loops 0x20 times, calling fwupdater_draw_progress_step with an
 *   incrementing index and param_2. It then calls cpucom_poll_timeout_rst_high and drains
 *   a queue via cpucom_poll_timeout_rdy_is_low. It calls cpucom_spi_write_block with a
 *   base pointer from param_1+0x240, a constant 0xf0, a running offset starting at
 *   _DAT_800042c0+0x800000, and length 0x2000. If the result does not match _DAT_105a7ce8,
 *   it returns 0. Otherwise it calls cpucom_poll_timeout_rst_low, drains another queue via
 *   cpucom_poll_timeout_rdy_is_high, and increments the offset by 0x2000. Returns 1 on
 *   success.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int fwupdater_write_companion_blocks(void *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 1;
  iVar4 = _DAT_800042c0/*SDRAM*/ + 0x800000;
  uVar2 = 0;
  do {
    fwupdater_draw_progress_step(param_1,uVar2,param_2);
    cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)param_1 + 0x244)));
    iVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
    while (iVar1 != 0) {
      iVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
    }
    iVar1 = cpucom_spi_write_block((CpucomSpiDriver *)(uintptr_t)(*(int *)((int)param_1 + 0x240)), 0xf0, (const uint8_t *)(uintptr_t)(iVar4), 0x2000);
    if (iVar1 != (int)_DAT_105a7ce8/*ROM*/) {
      iVar3 = 0;
    }
    cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)param_1 + 0x244)));
    if (iVar3 != 0) {
      iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
      while (iVar1 != 0) {
        iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
      }
      iVar4 = iVar4 + 0x2000;
    }
    uVar2 = uVar2 + 1;
  } while ((uVar2 < 0x20) && (iVar3 != 0));
  return iVar3;
}
