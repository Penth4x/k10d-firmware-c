/* @k10d fwver_read_masked_byte @ 0x1046786c
 * name: verified (ROM-verified: FW version helper — reads byte at offset and masks with param_3)
 * unit: 146_firmware_update
 * purpose:
 *   Reads a byte from memory at param_1 + param_2 and returns its bitwise AND with param_3.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

byte fwver_read_masked_byte(int param_1,int param_2,byte param_3)

{
  return *(byte *)(param_1 + param_2) & param_3;
}
