/* @k10d fwver_get_flags @ 0x10467812
 * name: verified (structural evidence: reads byte 6 of FwVersion with mask 0xff)
 * unit: 146_firmware_update
 * purpose:
 *   Returns the flags byte (byte 6) from a FwVersion array.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

void fwver_get_flags(uint32_t obj)
{
  read_and_mask_byte_1046786c(obj, 6, 0xff);
}
