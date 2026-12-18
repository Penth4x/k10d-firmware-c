/* @k10d fwver_get_minor @ 0x1046774a
 * name: verified (structural evidence: reads byte 1 of FwVersion with mask 0xff)
 * unit: 146_firmware_update
 * purpose:
 *   Returns the minor version byte (byte 1) from a FwVersion array.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

uint32_t fwver_get_minor(uint32_t obj)
{
  return read_and_mask_byte_1046786c(obj, 1, 0xff);
}
