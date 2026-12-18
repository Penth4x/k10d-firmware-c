/* @k10d fwver_get_rev @ 0x1046777a
 * name: verified (structural evidence: reads byte 2 of FwVersion with mask 0xff)
 * unit: 146_firmware_update
 * purpose:
 *   Returns the revision byte (byte 2) from a FwVersion array.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

uint32_t fwver_get_rev(uint32_t obj)
{
  return read_and_mask_byte_1046786c(obj, 2, 0xff);
}
