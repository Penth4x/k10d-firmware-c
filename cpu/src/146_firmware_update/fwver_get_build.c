/* @k10d fwver_get_build @ 0x10467786
 * name: verified (structural evidence: reads byte 3 of FwVersion with mask 0xff)
 * unit: 146_firmware_update
 * purpose:
 *   Returns the build byte (byte 3) from a FwVersion array.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

uint32_t fwver_get_build(uint32_t obj)
{
  return read_and_mask_byte_1046786c(obj, 3, 0xff);
}
