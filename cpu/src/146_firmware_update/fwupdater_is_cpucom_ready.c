/* @k10d fwupdater_is_cpucom_ready @ 0x10468608
 * name: verified (structural evidence: calls release_pointer_at_offset_0xc on cpucom_ctx at +0x240, which traces to test_flag_set(spi+0x14))
 * unit: 146_firmware_update
 * purpose:
 *   Tests whether the companion CPUCOM SPI channel flag is set, indicating the companion
 *   MCU is ready for firmware update. Traces: release_pointer_at_offset_0xc →
 *   call_subroutine_on_object_field → test_flag_set(*(void **)(spi + 0x14)).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

uint32_t fwupdater_is_cpucom_ready(int raw_self)
{
  FwUpdater *obj = (FwUpdater *)raw_self;
  return release_pointer_at_offset_0xc((int)obj->cpucom_ctx);
}
