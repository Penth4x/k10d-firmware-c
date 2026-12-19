/* @k10d fwver_read_masked_byte @ 0x1046786c
 * name: verified (ROM-verified: FW version helper — reads byte at offset and masks with arg3)
 * unit: 146_firmware_update
 * purpose:
 *   Reads a byte from memory at raw_self + arg2 and returns its bitwise AND with arg3.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

byte fwver_read_masked_byte(int raw_self,int arg2,byte arg3)

{
  return *(byte *)(raw_self + arg2) & arg3;
}
