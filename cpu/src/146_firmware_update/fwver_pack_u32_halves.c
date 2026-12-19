/* @k10d fwver_pack_u32_halves @ 0x10467880
 * name: verified (ROM-verified: FW version helper — packs two 16-bit halves into BE u32)
 * unit: 146_firmware_update
 * purpose:
 *   Combines a 16-bit value in param_2 with a 16-bit value in param_3 shifted left by 16 bits into a single 32-bit word.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint fwver_pack_u32_halves(uint32_t param_1,uint param_2,int param_3)

{
  return param_3 << 0x10 | param_2;
}
