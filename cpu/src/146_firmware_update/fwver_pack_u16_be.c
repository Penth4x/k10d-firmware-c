/* @k10d fwver_pack_u16_be @ 0x10467876
 * name: verified (ROM-verified: FW version helper — packs high byte + low byte into BE u16)
 * unit: 146_firmware_update
 * purpose:
 *   Combines a high byte (arg3) and a low byte (arg2) into a 16-bit big-endian value.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

ushort fwver_pack_u16_be(uint32_t raw_self,ushort arg2,short arg3)

{
  return arg3 << 8 | arg2;
}
