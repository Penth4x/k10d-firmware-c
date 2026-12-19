/* @k10d fwver_pack_u16_be @ 0x10467876
 * name: verified (ROM-verified: FW version helper — packs high byte + low byte into BE u16)
 * unit: 146_firmware_update
 * purpose:
 *   Combines a high byte (param_3) and a low byte (param_2) into a 16-bit big-endian value.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

ushort fwver_pack_u16_be(uint32_t param_1,ushort param_2,short param_3)

{
  return param_3 << 8 | param_2;
}
