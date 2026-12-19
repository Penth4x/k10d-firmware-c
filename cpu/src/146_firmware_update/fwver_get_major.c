/* @k10d fwver_get_major @ 0x1046773e
 * name: verified (structural evidence: reads byte 0 of FwVersion with mask 0xff)
 * unit: 146_firmware_update
 * purpose:
 *   Returns the major version byte (byte 0) from a FwVersion array.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

uint32_t fwver_get_major(uint32_t obj)
{
   return fwver_read_masked_byte(obj, 0, 0xff);
}
