/* @k10d fwver_get_check @ 0x1046781e
 * name: verified (structural evidence: reads byte 7 of FwVersion with mask 0xff)
 * unit: 146_firmware_update
 * purpose:
 *   Returns the check byte (byte 7) from a FwVersion array.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

void fwver_get_check(uint32_t obj)
{
  read_and_mask_byte_1046786c(obj, 7, 0xff);
}
