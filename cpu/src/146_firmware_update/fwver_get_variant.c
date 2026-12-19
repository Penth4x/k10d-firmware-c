/* @k10d fwver_get_variant @ 0x10467806
 * name: verified (structural evidence: reads byte 6 of FwVersion with mask 0x10)
 * unit: 146_firmware_update
 * purpose:
 *   Returns the variant bits (byte 6, masked with 0x10) from a FwVersion array.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

void fwver_get_variant(uint32_t obj)
{
  read_and_mask_byte_1046786c(obj, 6, 0x10);
}
